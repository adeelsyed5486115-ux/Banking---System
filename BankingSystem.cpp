#include<iostream>
#include<string>
using namespace std;

class Customer {
private:

    int customerId;
    string name;
    string phone;

public:

    void createCustomer();
    void displayCustomer();
    int getCustomerId();

};

class Account {
private:

    int accountNumber;
    int customerId;
    double balance;

public:

    void createAccount();
    void deposit(double amount);
    void withdraw(double amount);
    void transfer(Account &receiver, double amount);
    void displayAccount();
    double getBalance();
    int getAccountNumber();

};

class Transaction {
private:

    string type;
    double amount;
    string date;

public:

    void addTransaction(string t, double a, string d);
    void displayTransaction();

};

void Customer::createCustomer() {

    cout << "Enter Customer ID: ";
    cin >> customerId;

    cout << "Enter Customer's Name: ";
    cin >> name;

    cout << "Customer's Phone: ";
    cin >> phone;


}

void Customer::displayCustomer() {

    cout << " ID: " << customerId << endl;
    cout << "Name: " << name << endl;
    cout << "Phone: " << phone << endl;

}

int  Customer::getCustomerId() {

    return customerId;

}

void Account::createAccount() {

    cout << "Enter Account Number: ";
    cin >> accountNumber;

    cout << "Enter Customer ID :";
    cin >> customerId;

    cout << "Enter Balance: ";
    cin >> balance;

}


void Account::deposit(double amount) {

    balance += amount;

}


void Account::withdraw(double amount) {

    if (amount > balance)
        cout << "Insufficient Balance!\n";

    else
        balance -= amount;

}

void Account::transfer(Account &receiver, double amount) {

    if (balance <= amount) {

        cout << "Insufficient Balance!\n";

    } else {

        balance -= amount;

        receiver.balance += amount;

    }
}


void Account:: displayAccount() {

    cout << "Account Number: " << accountNumber << endl;
    cout << "Customer ID: " << customerId << endl;
    cout << "Balance: " << balance << endl;

}

int Account::getAccountNumber() {

    return accountNumber;

}

double Account::getBalance() {

    return balance;

}

void Transaction::addTransaction(string t, double a, string d) {

    type = t;
    amount = a;
    date = d;

}


void Transaction::displayTransaction() {

    cout << "Type: " << type << endl;
    cout << "Amount: " << amount << endl;
    cout << "Date: " << date << endl;

}


int main() {
    Customer customers[100];
    Account accounts[100];
    Transaction transactions[500];

    int customerCount = 0;
    int accountCount = 0;
    int transactionCount = 0;

    int c;

    do {


        cout << "======== Banking System ========\n";
        cout << "1. Create Customer\n";
        cout << "2. Create Account\n";
        cout << "3. Deposit\n";
        cout << "4.Withdraw\n";
        cout << "5.Transfer\n";
        cout << "6. View Account\n";
        cout << "7.View Transaction\n";
        cout << "8.Exit\n";

        cout << "Enter Your Choice: ";
        cin >> c;

        switch (c) {
            case 1:
                customers[customerCount].createCustomer();;

                customerCount++;

                break;

            case 2:
                accounts[accountCount].createAccount();;

                accountCount++;

                break;

            case 3: {
                int accNo;
                double amount;

                cout << "Enter Account Number: ";
                cin >> accNo;

                cout << "Enter Deposit Amount: ";
                cin >> amount;

                bool found = false;

                for (int i = 0; i < accountCount; i++) {

                    if (accounts[i].getAccountNumber() == accNo) {

                        accounts[i].deposit(amount);

                        transactions[transactionCount].addTransaction("Deposit", amount, "Today");
                        transactionCount++;

                        cout << "Amount Deposited Successfully!\n";
                        found = true;
                        break;

                    }
                }

                if (!found)
                    cout << "Account not Found!\n";

                break;
            }

            case 4: {
                int accNo;
                double amount;
                bool found = false;

                cout << "Enter Account NUmber: ";
                cin >> accNo;

                cout << "Enter Amount to Withdraw: ";
                cin >> amount;

                for (int i = 0; i < accountCount; i++) {
                    if (accounts[i].getAccountNumber() == accNo) {

                        accounts[i].withdraw(amount);

                        transactions[transactionCount].addTransaction("Withdraw", amount, "Today");
                        transactionCount++;

                        cout << "Amount Withdrawed Successfully!\n";
                        found = true;
                        break;

                    }

                }

                if (!found)
                    cout << "Account not Found!\n";

                break;
            }

            case 5: {
                int senderAcc, receiverAcc;
                double amount;

                cout << "Enter Sender Account: ";
                cin >> senderAcc;

                cout << "Enter Receiver Account: ";
                cin >> receiverAcc;

                cout << "Enter Amount: ";
                cin >> amount;

                for (int i = 0; i < accountCount; i++) {
                    if (accounts[i].getAccountNumber() == senderAcc) {
                        for (int j = 0; j < accountCount; j++) {

                            if (accounts[j].getAccountNumber() == receiverAcc) {
                                accounts[i].transfer(accounts[j], amount);

                                transactions[transactionCount].addTransaction("Transfer", amount, "Today");
                                transactionCount++;

                                cout << "Transfer Successful!\n";
                                break;

                            }
                        }
                        break;
                    }
                }
                break;
            }

            case 6: {
                int accNo;

                cout << "Enter Account Number: ";
                cin >> accNo;

                bool found = false;

                for (int i = 0; i < accountCount; i++) {

                    if (accounts[i].getAccountNumber() == accNo) {

                        accounts[i].displayAccount();
                        found = true;
                        break;

                    }
                }

                if (!found)
                    cout << "Account not found!\n";

                break;

            }

            case 7: {
                if (transactionCount == 0) {
                    cout << "No Transaction Found!\n";
                }

                else {
                    for (int i = 0; i < transactionCount; i++) {

                        transactions[i].displayTransaction();
                        cout << endl;

                    }
                }

                break;
            }


            case 8:

                cout << "Thank You!\n";
                break;

            default:

                cout << "Invallid Choice! Please try again!\n";
                break;
                
        }

        } while (c != 8);

        return 0;

}
