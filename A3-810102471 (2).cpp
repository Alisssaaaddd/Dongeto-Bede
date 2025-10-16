#include <cmath>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;


const string EMPTY_BORROWER = " ";
const int EQUALLY_BORROWER_VALUE = 0;
const int EMPTY_BORROWER_VALUE = -1;
const int SETTELED = 0;

const char COMMA = ',';
const char SEMICOLON = ';';
const char COLON = ':';
const string TYPE_EQUALLY = "equally";
const string TYPE_UNEQUALLY = "unequally";
const string TYPE_ADJUSTMENT = "adjustment";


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

typedef vector<Payments> Pay_Vec;
typedef vector<Expenses> Exp_Vec;
typedef vector<Users> Users_Vec;

ifstream make_ifstream(string fileName);
int check_controll_arguments(int argc);
vector<string> split_string(const string& str, char delim);
void read_users_data(ifstream& file, Users_Vec& users);
void read_expenses_data(ifstream& file, Exp_Vec& expenses);
void remove_semicolon(Exp_Vec& expenses);
void remove_colon_payers(Exp_Vec& expenses);
void remove_colon_borrowers(Exp_Vec& expenses);
void add_payers_preMoney(Expenses exp, Users_Vec& users);
double sum_preMoneys(Expenses exp, Users_Vec& users);
double sum_borroMoney(Expenses exp, Users_Vec& users);
int check_name(string name, Users_Vec users);
double approximate(double x);
void calculate_unequally(Expenses exp, Users_Vec& users);
void calculate_adjustmently(Expenses exp, Users_Vec& users);
void calculate_equally(Expenses exp, Users_Vec& users);
void divide_between_all(Expenses exp, Users_Vec& users);
void divide_between_borrowers(Expenses exp, Users_Vec& users);
void identify(Exp_Vec& expenses, Users_Vec& users);
void sort_vector_ascending(Users_Vec& debtors);
void sort_vector_descending(Users_Vec& creditors);
Users_Vec recognize_creditors(Users_Vec& users);
Users_Vec recognize_debtors(Users_Vec& users);
void sort_pays(Pay_Vec& optimizedPays);
Pay_Vec optimize(Users_Vec& debtors, Users_Vec& creditors);
void display_facture(Pay_Vec pays);


int main(int argc, char* argv[])
{
    check_controll_arguments(argc);
    string usersData = argv[1];
    string expensesData = argv[2];
    ifstream usersFile = make_ifstream(usersData);
    ifstream expensesFile = make_ifstream(expensesData);

    Users_Vec users;
    Exp_Vec expenses;
    Users_Vec creditors;
    Users_Vec debtors;
    Pay_Vec optimizedPays;

    read_users_data(usersFile, users);
    read_expenses_data(expensesFile, expenses);
    remove_semicolon(expenses);
    remove_colon_payers(expenses);
    remove_colon_borrowers(expenses);
    identify(expenses, users);
    creditors = recognize_creditors(users);
    debtors = recognize_debtors(users);
    sort_vector_descending(creditors);
    sort_vector_ascending(debtors);
    optimizedPays = optimize(debtors, creditors);
    sort_pays(optimizedPays);
    display_facture(optimizedPays);
    return 0;
}


ifstream make_ifstream(string fileName)
{
    ifstream file(fileName);
    return file;
}

int check_controll_arguments(int argc)
{
    if (argc < 2) {
        cout << "Error\n";
        return 0;
    }
    return 1;
}

vector<string> split_string(const string& str, char delim)
{
    vector<string> strings;
    string::size_type pos = 0;
    string::size_type prev = 0;
    while ((pos = str.find(delim, prev)) != string::npos) {
        strings.push_back(str.substr(prev, pos - prev));
        prev = pos + sizeof(char);
    }
    strings.push_back(str.substr(prev));
    return strings;
}

void read_users_data(ifstream& file, Users_Vec& users)
{
    string line;
    getline(file, line);
    while (getline(file, line)) {
        Users newUser;
        newUser.person = line;
        newUser.money = 0.0;
        users.push_back(newUser);
    }
}

void read_expenses_data(ifstream& file, Exp_Vec& expenses)
{
    string line;
    getline(file, line);
    while (getline(file, line)) {
        vector<string> spilitedLine = split_string(line, COMMA);
        Expenses newExpenses;
        newExpenses.type = spilitedLine[0];
        newExpenses.payers.push_back(spilitedLine[1]);
        newExpenses.borrowers.push_back(spilitedLine[2]);
        expenses.push_back(newExpenses);
    }
}

void remove_semicolon(Exp_Vec& expenses)
{
    vector<string> temp_payers;
    for (int i = 0; i < expenses.size(); i++) {
        temp_payers = split_string(expenses[i].payers[0], SEMICOLON);
        expenses[i].payers = temp_payers;
    }

    vector<string> temp_borrowers;
    for (int i = 0; i < expenses.size(); i++) {
        temp_borrowers = split_string(expenses[i].borrowers[0], SEMICOLON);
        expenses[i].borrowers = temp_borrowers;
    }
}

void remove_colon_payers(Exp_Vec& expenses)
{
    for (int j = 0; j < expenses.size(); j++) {
        for (int i = 0; i < expenses[j].payers.size(); i++) {
            vector<string> parts = split_string(expenses[j].payers[i], COLON);
            expenses[j].payers[i] = parts[0];
            expenses[j].payersValue.push_back(stod(parts[1]));
        }
    }
}

void remove_colon_borrowers(Exp_Vec& expenses)
{
    for (int j = 0; j < expenses.size(); j++) {

        for (int i = 0; i < expenses[j].borrowers.size(); i++) {
            vector<string> parts = split_string(expenses[j].borrowers[i], COLON);

            if (parts.size() == 1) {
                if (parts[0] != "") {
                    expenses[j].borrowers[i] = parts[0];
                    expenses[j].borrowersValue.push_back(EQUALLY_BORROWER_VALUE);
                }

                else {
                    expenses[j].borrowers[i] = EMPTY_BORROWER;
                    expenses[j].borrowersValue.push_back(EMPTY_BORROWER_VALUE);
                }
            }

            else {
                expenses[j].borrowers[i] = parts[0];
                expenses[j].borrowersValue.push_back(stod(parts[1]));
            }
        }
    }
}

void add_payers_preMoney(Expenses exp, Users_Vec& users)
{
    for (int i = 0; i < users.size(); i++) {
        for (int j = 0; j < exp.payers.size(); j++) {
            if (users[i].person == exp.payers[j]) {
                users[i].money += exp.payersValue[j];
            }
        }
    }
}

double sum_preMoneys(Expenses exp, Users_Vec& users)
{
    double sum = 0;
    for (int i = 0; i < users.size(); i++) {
        for (int j = 0; j < exp.payers.size(); j++) {
            if (users[i].person == exp.payers[j]) {
                users[i].money += exp.payersValue[j];
                sum += exp.payersValue[j];
            }
        }
    }
    return sum;
}

double sum_borroMoney(Expenses exp, Users_Vec& users)
{
    double sum = 0;
    for (int i = 0; i < users.size(); i++) {
        for (int j = 0; j < exp.borrowers.size(); j++) {
            if (users[i].person == exp.borrowers[j]) {
                users[i].money -= exp.borrowersValue[j];
                sum += exp.borrowersValue[j];
            }
        }
    }
    return sum;
}

int check_name(string name, Users_Vec users)
{
    for (int i = 0; i < users.size(); i++) {
        if (users[i].person == name)
            return i;
    }
    return -1;
}

double approximate(double x)
{
    return (floor(x * 100.0) / 100.0);
}

void calculate_unequally(Expenses exp, Users_Vec& users)
{
    add_payers_preMoney(exp, users);
    int index;
    for (int i = 0; i < exp.borrowers.size(); i++) {
        index = check_name(exp.borrowers[i], users);
        users[index].money -= exp.borrowersValue[i];
    }
}

void calculate_adjustmently(Expenses exp, Users_Vec& users)
{
    double sum = sum_preMoneys(exp, users) - sum_borroMoney(exp, users);
    for (int i = 0; i < users.size(); i++) {
        if (users[i].person == exp.borrowers.back()) {
            users[i].money -= sum - (approximate(sum / users.size()) * (users.size() - 1));
        } else {
            users[i].money -= approximate(sum / users.size());
        }
    }
}

void divide_between_all(Expenses exp, Users_Vec& users)
{
    double sum = sum_preMoneys(exp, users);
    for (int i = 0; i < users.size(); i++) {
        if (i == users.size() - 1) {
            users[i].money -= sum - (approximate(sum / users.size()) * (users.size() - 1));
        } else {
            users[i].money -= approximate(sum / users.size());
        }
    }
}

void divide_between_borrowers(Expenses exp, Users_Vec& users)
{
    int index;
    double sum = sum_preMoneys(exp, users);

    for (int i = 0; i < exp.borrowers.size(); i++) {
        if (i == exp.borrowers.size() - 1) {
            index = check_name(exp.borrowers[i], users);
            users[index].money -= sum - (approximate(sum / exp.borrowers.size()) * (exp.borrowers.size() - 1));
        } else {
            index = check_name(exp.borrowers[i], users);
            users[index].money -= approximate(sum / exp.borrowers.size());
        }
    }
}

void calculate_equally(Expenses exp, Users_Vec& users)
{
    if (exp.borrowersValue[0] == EMPTY_BORROWER_VALUE) {
        divide_between_all(exp, users);
    }

    else {
        divide_between_borrowers(exp, users);
    }
}

void identify(Exp_Vec& expenses, Users_Vec& users)
{
    for (int i = 0; i < expenses.size(); i++) {
        if (expenses[i].type == TYPE_EQUALLY) {
            calculate_equally(expenses[i], users);
        }

        if (expenses[i].type == TYPE_UNEQUALLY) {
            calculate_unequally(expenses[i], users);
        }

        if (expenses[i].type == TYPE_ADJUSTMENT) {
            calculate_adjustmently(expenses[i], users);
        }
    }
}

void sort_vector_ascending(Users_Vec& debtors)
{
    for (int i = 0; i < debtors.size() - 1; i++) {
        for (int j = 0; j < debtors.size() - i - 1; j++) {
            if (debtors[j].money > debtors[j + 1].money) {
                swap(debtors[j], debtors[j + 1]);
            }

            else if (debtors[j].money == debtors[j + 1].money) {
                if (debtors[j].person > debtors[j + 1].person) {
                    swap(debtors[j], debtors[j + 1]);
                }
            }
        }
    }
}

void sort_vector_descending(Users_Vec& creditors)
{
    for (int i = 0; i < creditors.size() - 1; i++) {
        for (int j = 0; j < creditors.size() - i - 1; j++) {
            if (creditors[j].money < creditors[j + 1].money)
                swap(creditors[j], creditors[j + 1]);

            else if (creditors[j].money == creditors[j + 1].money) {
                if (creditors[j].person < creditors[j + 1].person)
                    swap(creditors[j], creditors[j + 1]);
            }
        }
    }
}

Users_Vec recognize_creditors(Users_Vec& users)
{
    Users_Vec creditors;
    for (int i = 0; i < users.size(); i++) {
        if (users[i].money > 0)
            creditors.push_back(users[i]);
    }

    return creditors;
}

Users_Vec recognize_debtors(Users_Vec& users)
{
    Users_Vec debtors;
    for (int i = 0; i < users.size(); i++) {
        if (users[i].money < 0)
            debtors.push_back(users[i]);
    }

    return debtors;
}

void sort_pays(Pay_Vec& optimizedPays)
{
    for (int i = 0; i < optimizedPays.size() - 1; i++) {
        for (int j = 0; j < optimizedPays.size() - i - 1; j++) {
            if (optimizedPays[j].value < optimizedPays[j + 1].value)
                swap(optimizedPays[j], optimizedPays[j + 1]);

            else if (optimizedPays[j].value == optimizedPays[j + 1].value) {
                if (optimizedPays[j].debtor > optimizedPays[j + 1].debtor)
                    swap(optimizedPays[j], optimizedPays[j + 1]);
                else if (optimizedPays[j].debtor == optimizedPays[j + 1].debtor) {
                    if (optimizedPays[j].creditor > optimizedPays[j + 1].creditor)
                        swap(optimizedPays[j], optimizedPays[j + 1]);
                }
            }
        }
    }
}

void display_facture(Pay_Vec pays)
{

    for (int i = 0; i < pays.size(); i++)
        cout << pays[i].debtor << " -> "
             << pays[i].creditor << ": " << pays[i].value << endl;
}

Pay_Vec optimize(Users_Vec& debtors, Users_Vec& creditors)
{
    Pay_Vec optimized_pays;
    for (auto& D : debtors) {
        if (D.money == 0) {
            continue;
        }
        for (auto& C : creditors) {
            if (D.money == 0) {
                break;
            }
            if (C.money == 0) {
                continue;
            }
            double remainder = D.money + C.money;
            if (remainder > 0) {
                Payments temp;
                temp.debtor = D.person;
                temp.creditor = C.person;
                temp.value = fabs(D.money);
                optimized_pays.push_back(temp);
                C.money = remainder;
                D.money = 0;
            } else {
                Payments temp;
                temp.debtor = D.person;
                temp.creditor = C.person;
                temp.value = fabs(C.money);
                optimized_pays.push_back(temp);
                D.money = remainder;
                C.money = 0;
            }
        }
    }
    return optimized_pays;
}

