#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>  // For rand()
#include <iomanip>

using namespace std;

const int MAX_USERS = 100;

// Struct to represent a transaction
struct Transaction {
    string id;
    string sender;
    string recipient;
    string data;
    string hash;
};

// Function to calculate a simple hash
string simpleHash(const string &str) {
    unsigned long long hashValue = 0;
    for (char c : str) {
        hashValue += static_cast<int>(c);
    }
    return to_string(hashValue);
}

// Function to display the main menu
void displayMenu() {
    cout << "\nMenu:\n";
    cout << "1. Register\n";
    cout << "2. Login\n";
    cout << "3, Delete account\n";
    cout << "4. Exit\n";
    cout << "Enter your choice: ";
}

// Function to initialize user balance
void initializeBalance(const string &username, double balance) {
    ofstream outFile("balances.txt", ios::app);
    outFile << username << " " << balance << endl;
    outFile.close();
}

// Function to get a user's balance
double getUserBalance(const string &username) {
    ifstream inFile("balances.txt");
    string user;
    double balance;

    while (inFile >> user >> balance) {
        if (user == username) {
            inFile.close();
            return balance;
        }
    }
    inFile.close();
    return 0.0;
}

// Function to update user balance
void updateUserBalance(const string &username, double amount) {
    ifstream inFile("balances.txt");
    ofstream outFile("temp.txt");

    string user;
    double balance;
    bool updated = false;

    while (inFile >> user >> balance) {
        if (user == username) {
            balance += amount;  // Update balance
            updated = true;
        }
        outFile << user << " " << balance << endl;
    }

    if (!updated) {
        outFile << username << " " << amount << endl;
    }

    inFile.close();
    outFile.close();
    remove("balances.txt");
    rename("temp.txt", "balances.txt");
}
bool usernameExists(const string &username) {
    ifstream inFile("users.txt");
    string user, pass;
    while (inFile >> user >> pass) {
        if (user == username) {
            return true;
        }
    }
    return false;
}

// Function to validate strong password
bool isStrongPassword(const string &password) {
    bool hasUpper = false, hasDigit = false, hasSpecial = false;

    for (char c : password) {
        if (isupper(c)) hasUpper = true;
        if (isdigit(c)) hasDigit = true;
        if (ispunct(c)) hasSpecial = true;
    }
    return hasUpper && hasDigit && hasSpecial;
}


// Function to register a new user
void registerUser() {
    string username, password;
    double initialBalance;

    while (true) {
        cout << "Enter username: ";
        cin >> username;
        if (usernameExists(username)) {
            cout << "Username already exists. Try a different one.\n";
        } else {
            break;
        }
    }

    while (true) {
        cout << "Enter a strong password (1 uppercase, 1 digit, 1 special character): ";
        cin >> password;
        if (isStrongPassword(password)) {
            break;
        } else {
            cout << "Password is not strong enough. Try again.\n";
        }
    }

    cout << "Enter initial balance: ";
    cin >> initialBalance;

    ofstream outFile("users.txt", ios::app);
    outFile << username << " " << password << endl;
    outFile.close();

    initializeBalance(username, initialBalance);
    cout << "Registration successful!\n";
}
// Function to login a user
bool loginUser(string &currentUser) {
    string username, password;
    cout << "Enter username: ";
    cin >> username;
    cout << "Enter password: ";
    cin >> password;

    ifstream inFile("users.txt");
    string fileUsername, filePassword;

    while (inFile >> fileUsername >> filePassword) {
        if (fileUsername == username && filePassword == password) {
            currentUser = username;
            inFile.close();
            cout << "Login successful!\n";
            return true;
        }
    }

    inFile.close();
    cout << "Invalid credentials.\n";
    return false;
}

// Function to delete an account
void deleteAccount() {
    string username, password;
    cout << "Enter username: ";
    cin >> username;
    cout << "Enter password: ";
    cin >> password;

    ifstream inFile("users.txt");
    ofstream tempFile("temp.txt");

    string fileUsername, filePassword;
    bool accountDeleted = false;

    while (inFile >> fileUsername >> filePassword) {
        if (fileUsername == username && filePassword == password) {
            cout << "Are you sure you want to delete your account? (y/n): ";
            char confirm;
            cin >> confirm;
            if (tolower(confirm) == 'y') {
                accountDeleted = true;
                cout << "Account deleted successfully.\n";
                continue;
            }
        }
        tempFile << fileUsername << " " << filePassword << endl;
    }

    inFile.close();
    tempFile.close();

    remove("users.txt");
    rename("temp.txt", "users.txt");

    if (!accountDeleted) {
        cout << "Account not found or deletion canceled.\n";
    }
}


// Function to add a transaction
void addTransaction(const string &currentUser) {
    string recipient, data;
    double amount;

    cout << "Enter recipient's username: ";
    cin >> recipient;

    // Check if recipient exists
    ifstream userFile("users.txt");
    string fileUsername, filePassword;
    bool recipientExists = false;

    while (userFile >> fileUsername >> filePassword) {
        if (fileUsername == recipient) {
            recipientExists = true;
            break;
        }
    }
    userFile.close();

    if (!recipientExists) {
        cout << "Recipient does not exist.\n";
        return;
    }

    cout << "Enter transaction amount: ";
    cin >> amount;

    // Check sender balance
    double senderBalance = getUserBalance(currentUser);
    if (senderBalance < amount) {
        cout << "Insufficient balance!\n";
        return;
    }

    // Create transaction
    string txnID = currentUser + "-" + to_string(rand());
    Transaction txn = {txnID, currentUser, recipient, to_string(amount), ""};
    txn.hash = simpleHash(txn.id + txn.sender + txn.recipient + txn.data);

    // Save transaction
    ofstream txnFile(currentUser + "_transactions.txt", ios::app);
    txnFile << txn.id << " " << txn.sender << " " << txn.recipient << " " << txn.data << " " << txn.hash << endl;
    txnFile.close();

    // Update balances
    updateUserBalance(currentUser, -amount);
    updateUserBalance(recipient, amount);

    cout << "Transaction successful!\n";
}

// Function to view transactions
void viewTransactions(const string &currentUser) {
    ifstream txnFile(currentUser + "_transactions.txt");
    string txnID, sender, recipient, data, hash;
    bool found = false;

    while (txnFile >> txnID >> sender >> recipient >> data >> hash) {
        cout << "Transaction ID: " << txnID << endl;
        cout << "Sender: " << sender << endl;
        cout << "Recipient: " << recipient << endl;
        cout << "Amount: " << data << endl;
        cout << "Hash: " << hash << endl;
        cout << "-----------------------------\n";
        found = true;
    }

    if (!found) {
        cout << "No transactions found.\n";
    }
    txnFile.close();
}

int main() {
    string currentUser = "";
    int choice;

    while (true) {
        displayMenu();
        cin >> choice;

        if (choice == 1) {
            registerUser();
        } else if (choice == 2) {
            if (loginUser(currentUser)) {
                int userChoice;
                while (true) {
                    cout << "\nLogged in as " << currentUser << "\n";
                    cout << "1. Add Transaction\n";
                    cout << "2. View Transactions\n";
                    cout << "3. View Balance\n";
                    cout << "4. Logout\n";
                    cout << "Enter your choice: ";
                    cin >> userChoice;

                    if (userChoice == 1) {
                        addTransaction(currentUser);
                    } else if (userChoice == 2) {
                        viewTransactions(currentUser);
                    } else if (userChoice == 3) {
                        cout << "Current Balance: " << getUserBalance(currentUser) << "\n";
                    } else if (userChoice == 4) {
                        cout << "Logged out successfully.\n";
                        currentUser = "";
                        break;
                    } else {
                        cout << "Invalid choice. Please try again.\n";
                    }
                }
            }
        } else  if(choice==3){
            deleteAccount();
        } else if (choice == 4) {
            cout << "Exiting program.\n";
            break;
        } else {
            cout << "Invalid choice. Please try again.\n";
        }
    }

    return 0;
}
