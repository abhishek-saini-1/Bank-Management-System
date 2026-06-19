#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
using namespace std;

class BankAccount {
public:
    int accountNo;
    string name;
    double balance;
};

void createAccount() {
    BankAccount acc;

    cout << "\nEnter Account Number: ";
    cin >> acc.accountNo;
    cin.ignore();

    cout << "Enter Customer Name: ";
    getline(cin, acc.name);

    cout << "Enter Initial Deposit: ";
    cin >> acc.balance;

    ofstream file("customers.txt", ios::app);
    file << acc.accountNo << "," << acc.name << "," << acc.balance << endl;
    file.close();

    cout << "\nAccount Created Successfully!\n";
}

void displayAccounts() {
    ifstream file("customers.txt");
    string line;

    cout << "\n===== CUSTOMER RECORDS =====\n";

    while (getline(file, line)) {
        stringstream ss(line);
        string accNo, name, balance;

        getline(ss, accNo, ',');
        getline(ss, name, ',');
        getline(ss, balance, ',');

        cout << "\nAccount No : " << accNo;
        cout << "\nName       : " << name;
        cout << "\nBalance    : Rs. " << balance << endl;
    }

    file.close();
}

void depositMoney() {
    int accNo;
    double amount;
    bool found = false;

    cout << "\nEnter Account Number: ";
    cin >> accNo;

    cout << "Enter Deposit Amount: ";
    cin >> amount;

    ifstream file("customers.txt");
    vector<string> records;
    string line;

    while (getline(file, line)) {
        stringstream ss(line);
        string a, n, b;

        getline(ss, a, ',');
        getline(ss, n, ',');
        getline(ss, b, ',');

        if (stoi(a) == accNo) {
            double balance = stod(b);
            balance += amount;

            records.push_back(a + "," + n + "," + to_string(balance));
            found = true;
        } else {
            records.push_back(line);
        }
    }

    file.close();

    ofstream out("customers.txt");
    for (string record : records)
        out << record << endl;

    out.close();

    if (found)
        cout << "\nAmount Deposited Successfully!\n";
    else
        cout << "\nAccount Not Found!\n";
}

void withdrawMoney() {
    int accNo;
    double amount;
    bool found = false;

    cout << "\nEnter Account Number: ";
    cin >> accNo;

    cout << "Enter Withdrawal Amount: ";
    cin >> amount;

    ifstream file("customers.txt");
    vector<string> records;
    string line;

    while (getline(file, line)) {
        stringstream ss(line);
        string a, n, b;

        getline(ss, a, ',');
        getline(ss, n, ',');
        getline(ss, b, ',');

        if (stoi(a) == accNo) {
            double balance = stod(b);

            if (amount > balance) {
                cout << "\nInsufficient Balance!\n";
                records.push_back(line);
            } else {
                balance -= amount;
                records.push_back(a + "," + n + "," + to_string(balance));
                cout << "\nWithdrawal Successful!\n";
            }

            found = true;
        } else {
            records.push_back(line);
        }
    }

    file.close();

    ofstream out("customers.txt");
    for (string record : records)
        out << record << endl;

    out.close();

    if (!found)
        cout << "\nAccount Not Found!\n";
}

void checkBalance() {
    int accNo;
    bool found = false;

    cout << "\nEnter Account Number: ";
    cin >> accNo;

    ifstream file("customers.txt");
    string line;

    while (getline(file, line)) {
        stringstream ss(line);
        string a, n, b;

        getline(ss, a, ',');
        getline(ss, n, ',');
        getline(ss, b, ',');

        if (stoi(a) == accNo) {
            cout << "\nName    : " << n;
            cout << "\nBalance : Rs. " << b << endl;
            found = true;
            break;
        }
    }

    file.close();

    if (!found)
        cout << "\nAccount Not Found!\n";
}

int main() {
    int choice;

    do {
        cout << "\n================================";
        cout << "\n      BANK MANAGEMENT SYSTEM";
        cout << "\n================================";
        cout << "\n1. Create Account";
        cout << "\n2. Deposit Money";
        cout << "\n3. Withdraw Money";
        cout << "\n4. Check Balance";
        cout << "\n5. Display All Accounts";
        cout << "\n6. Exit";
        cout << "\n\nEnter Choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                createAccount();
                break;

            case 2:
                depositMoney();
                break;

            case 3:
                withdrawMoney();
                break;

            case 4:
                checkBalance();
                break;

            case 5:
                displayAccounts();
                break;

            case 6:
                cout << "\nThank You!\n";
                break;

            default:
                cout << "\nInvalid Choice!\n";
        }

    } while (choice != 6);

    return 0;
}