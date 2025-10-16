#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <cmath>
#include <stdexcept>
#include <algorithm>

using namespace std;

const string EMPTY_BORROWER = " ";
const int EQUALLY_BORROWER_VALUE = 0;
const int EMPTY_BORROWER_VALUE = -1;
const int SETTLED = 0;

struct Users {
    string person;
    double money;
};

struct Expenses {
    string type;
    vector<string> payers;
    vector<string> borrowers;
    vector<double> payersValue;
    vector<double> borrowersValue;
};

struct Payments {
    string debtor;
    string creditor;
    double value;
};

ifstream ifStreamMaker(const string& fileName) {
    ifstream file(fileName);
    if (!file.is_open()) {
        throw runtime_error("Unable to open file: " + fileName);
    }
    return file;
}

vector<string> splitString(const string& str, char delim) {
    vector<string> strings;
    stringstream ss(str);
    string item;
    while (getline(ss, item, delim)) {
        strings.push_back(item);
    }
    return strings;
}

void readUsersData(ifstream& file, vector<Users>& users) {
    string line;
    getline(file, line); // Skip header
    while (getline(file, line)) {
        Users newUser;
        newUser.person = line;
        newUser.money = 0.0;
        users.push_back(newUser);
    }
}

void readExpensesData(ifstream& file, vector<Expenses>& expenses) {
    string line;
    getline(file, line); // Skip header
    while (getline(file, line)) {
        vector<string> splitLine = splitString(line, ',');
        if (splitLine.size() < 3) {
            throw runtime_error("Invalid expense data: " + line);
        }
        Expenses newExpense;
        newExpense.type = splitLine[0];
        newExpense.payers = splitString(splitLine[1], ';');
        newExpense.borrowers = splitString(splitLine[2], ';');
        expenses.push_back(newExpense);
    }
}

void addPayersPreMoney(const Expenses& exp, vector<Users>& users) {
    for (const string& payer : exp.payers) {
        auto it = find_if(users.begin(), users.end(), [&payer](const Users& user) {
            return user.person == payer;
        });
        if (it != users.end()) {
            size_t index = distance(users.begin(), it);
            users[index].money += exp.payersValue[index];
        }
    }
}

void calculateUnequally(const Expenses& exp, vector<Users>& users) {
    addPayersPreMoney(exp, users);
    for (size_t i = 0; i < exp.borrowers.size(); ++i) {
        auto it = find_if(users.begin(), users.end(), [&exp, i](const Users& user) {
            return user.person == exp.borrowers[i];
        });
        if (it != users.end()) {
            size_t index = distance(users.begin(), it);
            users[index].money -= exp.borrowersValue[i];
        }
    }
}

void calculateAdjustmently(const Expenses& exp, vector<Users>& users) {
    double sum = 0;
    for (const double& value : exp.payersValue) {
        sum += value;
    }
    double avg = sum / users.size();
    for (Users& user : users) {
        user.money -= avg;
    }
}

void identify(vector<Expenses>& expenses, vector<Users>& users) {
    for (const Expenses& exp : expenses) {
        if (exp.type == "unequally") {
            calculateUnequally(exp, users);
        } else if (exp.type == "adjustment") {
            calculateAdjustmently(exp, users);
        }
    }
}

void sortUsersAscending(vector<Users>& users) {
    sort(users.begin(), users.end(), [](const Users& a, const Users& b) {
        return a.money < b.money;
    });
}

void sortUsersDescending(vector<Users>& users) {
    sort(users.begin(), users.end(), [](const Users& a, const Users& b) {
        return a.money > b.money;
    });
}

vector<Payments> optimizePayments(vector<Users>& debtors, vector<Users>& creditors) {
    vector<Payments> optimizedPays;
    size_t i = 0, j = 0;
    while (i < debtors.size() && j < creditors.size()) {
        double amount = min(fabs(debtors[i].money), creditors[j].money);
        if (amount > 0) {
            Payments payment;
            payment.debtor = debtors[i].person;
            payment.creditor = creditors[j].person;
            payment.value = amount;
            optimizedPays.push_back(payment);
            debtors[i].money += amount;
            creditors[j].money -= amount;
        }
        if (debtors[i].money == 0) {
            ++i;
        }
        if (creditors[j].money == 0) {
            ++j;
        }
    }
    return optimizedPays;
}

void displayPayments(const vector<Payments>& pays) {
    for (const Payments& payment : pays) {
        cout << payment.debtor << " -> " << payment.creditor << ": " << payment.value << endl;
    }
}

int main(int argc, char* argv[]) {
    try {
        if (argc < 3) {
            cerr << "Usage: " << argv[0] << " <users_file> <expenses_file>" << endl;
            return 1;
        }

        ifstream usersFile = ifStreamMaker(argv[1]);
        ifstream expensesFile = ifStreamMaker(argv[2]);

        vector<Users> users;
        vector<Expenses> expenses;
        vector<Users> creditors;
        vector<Users> debtors;
        vector<Payments> optimizedPays;

        readUsersData(usersFile, users);
        readExpensesData(expensesFile, expenses);
        identify(expenses, users);

        for (const Users& user : users) {
            if (user.money > 0) {
                creditors.push_back(user);
            } else if (user.money < 0) {
                debtors.push_back(user);
            }
        }

        sortUsersDescending(creditors);
        sortUsersAscending(debtors);

        optimizedPays = optimizePayments(debtors, creditors);
        displayPayments(optimizedPays);

        return 0;
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }
}
