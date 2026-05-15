#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>

using namespace std;

class BankAccount {
public:
    int accNo;
    string name;
    double balance;
};

// Create Account
void createAccount() {

    BankAccount acc;

    cout << "\nEnter Account Number: ";
    cin >> acc.accNo;

    cin.ignore();

    cout << "Enter Customer Name: ";
    getline(cin, acc.name);

    cout << "Enter Initial Balance: ";
    cin >> acc.balance;

    ofstream file("bank.txt", ios::app);

    file << acc.accNo << endl;
    file << acc.name << endl;
    file << acc.balance << endl;

    file.close();

    cout << "\nAccount Created Successfully!\n";
}

// Read Accounts
vector<BankAccount> readAccounts() {

    vector<BankAccount> accounts;

    ifstream file("bank.txt");

    BankAccount acc;

    while (file >> acc.accNo) {

        file.ignore();

        getline(file, acc.name);

        file >> acc.balance;

        file.ignore();

        accounts.push_back(acc);
    }

    file.close();

    return accounts;
}

// Write Accounts
void writeAccounts(vector<BankAccount>& accounts) {

    ofstream file("bank.txt");

    for (int i = 0; i < accounts.size(); i++) {

        file << accounts[i].accNo << endl;
        file << accounts[i].name << endl;
        file << accounts[i].balance << endl;
    }

    file.close();
}

// Display All Accounts
void displayAccounts() {

    vector<BankAccount> accounts = readAccounts();

    if (accounts.size() == 0) {

        cout << "\nNo Accounts Found!\n";
        return;
    }

    cout << "\n====================================================\n";

    cout << left
         << setw(15) << "Account No"
         << setw(25) << "Name"
         << setw(15) << "Balance" << endl;

    cout << "====================================================\n";

    for (int i = 0; i < accounts.size(); i++) {

        cout << left
             << setw(15) << accounts[i].accNo
             << setw(25) << accounts[i].name
             << fixed << setprecision(2)
             << setw(15) << accounts[i].balance
             << endl;
    }
}

// Deposit Money
void depositMoney() {

    int number;
    double amount;
    bool found = false;

    cout << "\nEnter Account Number: ";
    cin >> number;

    cout << "Enter Deposit Amount: ";
    cin >> amount;

    vector<BankAccount> accounts = readAccounts();

    for (int i = 0; i < accounts.size(); i++) {

        if (accounts[i].accNo == number) {

            accounts[i].balance += amount;

            found = true;

            break;
        }
    }

    writeAccounts(accounts);

    if (found)
        cout << "\nMoney Deposited Successfully!\n";
    else
        cout << "\nAccount Not Found!\n";
}

// Withdraw Money
void withdrawMoney() {

    int number;
    double amount;
    bool found = false;

    cout << "\nEnter Account Number: ";
    cin >> number;

    cout << "Enter Withdraw Amount: ";
    cin >> amount;

    vector<BankAccount> accounts = readAccounts();

    for (int i = 0; i < accounts.size(); i++) {

        if (accounts[i].accNo == number) {

            if (amount > accounts[i].balance) {

                cout << "\nInsufficient Balance!\n";
                return;
            }

            accounts[i].balance -= amount;

            found = true;

            break;
        }
    }

    writeAccounts(accounts);

    if (found)
        cout << "\nWithdrawal Successful!\n";
    else
        cout << "\nAccount Not Found!\n";
}

// Check Balance
void checkBalance() {

    int number;
    bool found = false;

    cout << "\nEnter Account Number: ";
    cin >> number;

    vector<BankAccount> accounts = readAccounts();

    for (int i = 0; i < accounts.size(); i++) {

        if (accounts[i].accNo == number) {

            cout << "\n========== ACCOUNT DETAILS ==========\n";

            cout << "Account Number : " << accounts[i].accNo << endl;
            cout << "Customer Name  : " << accounts[i].name << endl;

            cout << "Balance        : "
                 << fixed << setprecision(2)
                 << accounts[i].balance << endl;

            found = true;

            break;
        }
    }

    if (!found)
        cout << "\nAccount Not Found!\n";
}

int main() {

    int choice;

    while (true) {

        cout << "\n\n========= BANK MANAGEMENT SYSTEM =========\n";

        cout << "1. Create Account\n";
        cout << "2. Deposit Money\n";
        cout << "3. Withdraw Money\n";
        cout << "4. Check Balance\n";
        cout << "5. Display All Accounts\n";
        cout << "6. Exit\n";

        cout << "\nEnter Your Choice: ";
        cin >> choice;

        if (cin.fail()) {

            cin.clear();
            cin.ignore(1000, '\n');

            cout << "\nInvalid Input!\n";

            continue;
        }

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
            cout << "\nProgram Exited Successfully!\n";
            return 0;

        default:
            cout << "\nInvalid Choice!\n";
        }
    }

    return 0;
}