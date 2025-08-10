#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <limits>

using namespace std;

class Account {
private:
    string owner;
    double balance;

public:
    Account() : owner(""), balance(0.0) {}
    Account(string ownerName, double initialBalance = 0.0) : owner(ownerName), balance(initialBalance) {}

    string getOwner() const { return owner; }
    double getBalance() const { return balance; }

    void deposit(double amount) {
        if (amount <= 0) {
            cout << "Deposit must be positive.\n";
            return;
        }
        balance += amount;
        cout << "Deposited $" << amount << " successfully.\n";
    }

    bool withdraw(double amount) {
        if (amount <= 0) {
            cout << "Withdrawal must be positive.\n";
            return false;
        }
        if (amount > balance) {
            cout << "Insufficient funds.\n";
            return false;
        }
        balance -= amount;
        cout << "Withdrew $" << amount << " successfully.\n";
        return true;
    }

    void display() const {
        cout << "Owner: " << owner << ", Balance: $" << balance << "\n";
    }

    // Save account data to file stream
    void save(ofstream& ofs) const {
        ofs << owner << '\n' << balance << '\n';
    }

    // Load account data from file stream
    void load(ifstream& ifs) {
        getline(ifs, owner);
        ifs >> balance;
        ifs.ignore(numeric_limits<streamsize>::max(), '\n');
    }
};

void saveAccounts(const map<int, Account>& accounts, const string& filename) {
    ofstream ofs(filename);
    if (!ofs) {
        cout << "Failed to open file for saving.\n";
        return;
    }
    ofs << accounts.size() << '\n';
    for (const auto& [id, account] : accounts) {
        ofs << id << '\n';
        account.save(ofs);
    }
    ofs.close();
    cout << "Accounts saved.\n";
}

void loadAccounts(map<int, Account>& accounts, const string& filename, int& nextId) {
    ifstream ifs(filename);
    if (!ifs) {
        cout << "No saved accounts found, starting fresh.\n";
        return;
    }
    size_t count;
    ifs >> count;
    ifs.ignore(numeric_limits<streamsize>::max(), '\n');
    for (size_t i = 0; i < count; i++) {
        int id;
        ifs >> id;
        ifs.ignore(numeric_limits<streamsize>::max(), '\n');
        Account acc;
        acc.load(ifs);
        accounts[id] = acc;
        if (id >= nextId) nextId = id + 1;
    }
    cout << count << " accounts loaded.\n";
}

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {
    map<int, Account> accounts;
    int nextAccountId = 1;
    const string filename = "accounts.dat";

    loadAccounts(accounts, filename, nextAccountId);

    int choice;
    while (true) {
        cout << "\nBank Account Management System\n";
        cout << "1. Create Account\n2. Deposit\n3. Withdraw\n4. Display Account\n5. Save & Exit\n";
        cout << "Choose an option: ";
        cin >> choice;

        if (cin.fail()) {
            cout << "Invalid input. Try again.\n";
            clearInput();
            continue;
        }

        if (choice == 5) {
            saveAccounts(accounts, filename);
            cout << "Exiting program.\n";
            break;
        }

        int id;
        double amount;
        string name;

        switch (choice) {
            case 1:
                cout << "Enter owner name: ";
                clearInput();
                getline(cin, name);
                if (name.empty()) {
                    cout << "Name cannot be empty.\n";
                    break;
                }
                accounts[nextAccountId] = Account(name);
                cout << "Account created with ID #" << nextAccountId << "\n";
                nextAccountId++;
                break;

            case 2:
                cout << "Enter account ID to deposit into: ";
                cin >> id;
                if (accounts.find(id) == accounts.end()) {
                    cout << "Account not found.\n";
                    break;
                }
                cout << "Enter amount to deposit: $";
                cin >> amount;
                accounts[id].deposit(amount);
                break;

            case 3:
                cout << "Enter account ID to withdraw from: ";
                cin >> id;
                if (accounts.find(id) == accounts.end()) {
                    cout << "Account not found.\n";
                    break;
                }
                cout << "Enter amount to withdraw: $";
                cin >> amount;
                accounts[id].withdraw(amount);
                break;

            case 4:
                cout << "Enter account ID to display: ";
                cin >> id;
                if (accounts.find(id) == accounts.end()) {
                    cout << "Account not found.\n";
                    break;
                }
                accounts[id].display();
                break;

            default:
                cout << "Invalid choice.\n";
        }
    }
    return 0;
}
