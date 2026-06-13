#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>

using namespace std;

class BankAccount {
private:
    int accountNumber;
    char name[50];
    float balance;

public:
    void createAccount();
    void displayAccount();
    void deposit();
    void withdraw();
    int getAccountNumber();
};

void BankAccount::createAccount() {

    cout << "Enter Account Number: ";
    cin >> accountNumber;

    cin.ignore();

    cout << "Enter Customer Name: ";
    cin.getline(name, 50);

    cout << "Enter Initial Balance: ";
    cin >> balance;
}

void BankAccount::displayAccount() {

    cout << "\nAccount Number : " << accountNumber;
    cout << "\nCustomer Name  : " << name;
    cout << "\nBalance        : " << balance << endl;
}

void BankAccount::deposit() {

    float amount;

    cout << "Enter Amount to Deposit: ";
    cin >> amount;

    balance += amount;

    cout << "Amount Deposited Successfully!\n";
}

void BankAccount::withdraw() {

    float amount;

    cout << "Enter Amount to Withdraw: ";
    cin >> amount;

    if(amount > balance) {
        cout << "Insufficient Balance!\n";
    }
    else {
        balance -= amount;
        cout << "Withdrawal Successful!\n";
    }
}

int BankAccount::getAccountNumber() {
    return accountNumber;
}

// Create Account
void createNewAccount() {

    BankAccount acc;

    ofstream file("bank.dat", ios::binary | ios::app);

    acc.createAccount();

    file.write((char*)&acc, sizeof(acc));

    file.close();

    cout << "\nAccount Created Successfully!\n";
}

// Display All Accounts
void displayAllAccounts() {

    BankAccount acc;

    ifstream file("bank.dat", ios::binary);

    while(file.read((char*)&acc, sizeof(acc))) {

        acc.displayAccount();

        cout << "--------------------------\n";
    }

    file.close();
}

// Deposit Amount
void depositMoney() {

    BankAccount acc;

    int accNo;
    bool found = false;

    fstream file("bank.dat", ios::binary | ios::in | ios::out);

    cout << "Enter Account Number: ";
    cin >> accNo;

    while(file.read((char*)&acc, sizeof(acc))) {

        if(acc.getAccountNumber() == accNo) {

            acc.deposit();

            int position = (int)file.tellg() - sizeof(acc);

            file.seekp(position);

            file.write((char*)&acc, sizeof(acc));

            found = true;

            break;
        }
    }

    file.close();

    if(!found) {
        cout << "Account Not Found!\n";
    }
}

// Withdraw Amount
void withdrawMoney() {

    BankAccount acc;

    int accNo;
    bool found = false;

    fstream file("bank.dat", ios::binary | ios::in | ios::out);

    cout << "Enter Account Number: ";
    cin >> accNo;

    while(file.read((char*)&acc, sizeof(acc))) {

        if(acc.getAccountNumber() == accNo) {

            acc.withdraw();

            int position = (int)file.tellg() - sizeof(acc);

            file.seekp(position);

            file.write((char*)&acc, sizeof(acc));

            found = true;

            break;
        }
    }

    file.close();

    if(!found) {
        cout << "Account Not Found!\n";
    }
}

// Search Account
void searchAccount() {

    BankAccount acc;

    int accNo;
    bool found = false;

    ifstream file("bank.dat", ios::binary);

    cout << "Enter Account Number: ";
    cin >> accNo;

    while(file.read((char*)&acc, sizeof(acc))) {

        if(acc.getAccountNumber() == accNo) {

            acc.displayAccount();

            found = true;

            break;
        }
    }

    file.close();

    if(!found) {
        cout << "Account Not Found!\n";
    }
}

int main() {

    int choice;

    do {

        cout << "\n========== BANK MANAGEMENT SYSTEM ==========\n";

        cout << "1. Create Account\n";
        cout << "2. Deposit Money\n";
        cout << "3. Withdraw Money\n";
        cout << "4. Check Account Details\n";
        cout << "5. Display All Accounts\n";
        cout << "6. Exit\n";

        cout << "Enter Your Choice: ";
        cin >> choice;

        switch(choice) {

            case 1:
                createNewAccount();
                break;

            case 2:
                depositMoney();
                break;

            case 3:
                withdrawMoney();
                break;

            case 4:
                searchAccount();
                break;

            case 5:
                displayAllAccounts();
                break;

            case 6:
                cout << "Exiting Program...\n";
                break;

            default:
                cout << "Invalid Choice!\n";
        }

    } while(choice != 6);

    return 0;
}