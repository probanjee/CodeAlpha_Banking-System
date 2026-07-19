/* Description:- Advanced Banking System in C++
This program simulates a simple banking system with user registration, login, account management, and transaction history.*/
#include <iostream>  
#include <vector>    // For dynamic arrays (vectors) to store lists of customers and transactions. It's flexible and resizes automatically.
#include <string>    // For string handling, like usernames and passwords. Makes text manipulation easy and safe.
#include <ctime>     // For time functions, specifically to get the current date/time for transaction timestamps. Adds realism to the system.
#include <iomanip>   // For output formatting, like setting precision for money amounts. Keeps displays clean and professional.
#include <limits>    // For input validation, to clear invalid inputs and prevent crashes from bad user entries.

using namespace std;  // Brings standard library stuff into scope so we don't have to prefix everything with "std::". Just makes code shorter.

// Enum for account types. This is a simple way to define constants for savings or checking accounts.
// Why? It makes the code readable and prevents magic numbers. Savings get interest, checking don't.
enum AccountType { SAVINGS, CHECKING };

/* ================= TRANSACTION CLASS =================
This class represents a single transaction. It stores what happened (deposit, withdrawal, etc.), how much, and when.
Why a class? Encapsulates data and behavior, making it reusable and easy to manage in lists.
*/
class Transaction {
public:
    string type;      // What kind of transaction (e.g., "Deposit" or "Interest").
    double amount;    // The money involved.
    string date;      // Timestamp for when it happened.

    // Constructor: Sets up a new transaction with type and amount, and grabs the current time.
    // Why? Automates the date-stamping so we don't forget it.
    Transaction(string t, double a) {
        type = t;
        amount = a;
        time_t now = time(0);  // Get current time from system.
        date = ctime(&now);    // Convert to readable string.
    }
};

/* ================= ACCOUNT CLASS =================
Manages an account's balance, transactions, and type. Handles deposits, withdrawals, etc.
Why a class? Groups related data and functions together, like a mini-bank account simulator.
*/
class Account {
private:
    int accountNumber;           // Unique ID for the account.
    double balance;              // Current money in the account.
    vector<Transaction> transactions;  // History of all transactions.
    AccountType type;            // Savings or checking—determines if interest applies.

public:
    // Constructor: Initializes a new account with a number, zero balance, and type.
    // Why? Ensures every account starts clean and consistent.
    Account(int accNo, AccountType accType) {
        accountNumber = accNo;
        balance = 0.0;
        type = accType;
    }

    // Getters: Simple functions to access private data.
    // Why? Keeps data encapsulated—other parts of the code can't mess with it directly.
    int getAccountNumber() { return accountNumber; }
    double getBalance() { return balance; }
    AccountType getType() { return type; }

    // Deposit: Adds money if the amount is positive.
    // Why? Prevents invalid deposits, updates balance, and logs it.
    void deposit(double amount) {
        if (amount <= 0) {
            cout << "❌ Deposit amount must be positive.\n";
            return;
        }
        balance += amount;
        transactions.push_back(Transaction("Deposit", amount));
        cout << "✅ Deposit successful. New balance: ₹" << fixed << setprecision(2) << balance << "\n";
    }

    // Withdraw: Removes money if possible.
    // Why? Checks for sufficient funds and validity, then logs it.
    bool withdraw(double amount) {
        if (amount <= 0) {
            cout << "❌ Withdrawal amount must be positive.\n";
            return false;
        }
        if (amount > balance) {
            cout << "❌ Insufficient balance.\n";
            return false;
        }
        balance -= amount;
        transactions.push_back(Transaction("Withdrawal", amount));
        cout << "✅ Withdrawal successful. New balance: ₹" << fixed << setprecision(2) << balance << "\n";
        return true;
    }

    // Transfer: Moves money to another account.
    // Why? Combines withdrawal and deposit logic, with checks for validity.
    bool transfer(Account &receiver, double amount) {
        if (this == &receiver) {  // Prevent self-transfer.
            cout << "❌ Cannot transfer to the same account.\n";
            return false;
        }
        if (withdraw(amount)) {
            receiver.balance += amount;
            receiver.transactions.push_back(Transaction("Transfer Received", amount));
            transactions.push_back(Transaction("Transfer Sent", amount));
            cout << "✅ Transfer successful.\n";
            return true;
        }
        return false;
    }

    // Calculate Interest: For savings accounts, adds 1% interest (simplified for demo).
    // Why? Makes savings accounts more realistic and advanced.
    void calculateInterest() {
        if (type == SAVINGS && balance > 0) {
            double interest = balance * 0.01;  // 1% interest.
            balance += interest;
            transactions.push_back(Transaction("Interest", interest));
            cout << "✅ Interest added: ₹" << fixed << setprecision(2) << interest << ". New balance: ₹" << balance << "\n";
        } else if (type == CHECKING) {
            cout << "ℹ️ Checking accounts do not earn interest.\n";
        }
    }

    // Show Transactions: Prints the history.
    // Why? Lets users review their activity.
    void showTransactions() {
        if (transactions.empty()) {
            cout << "No transactions found.\n";
            return;
        }
        cout << "\n--- Transaction History ---\n";
        for (auto &t : transactions) {
            cout << t.type << " | Amount: ₹" << fixed << setprecision(2) << t.amount << " | Date: " << t.date;
        }
    }
};

/* ================= CUSTOMER CLASS =================
   Represents a bank customer with login creds and an account.
   Why a class? Ties user data to their account for secure access.
*/
class Customer {
private:
    string username;
    string password;
    Account account;

public:
    // Constructor: Sets up a customer with username, password, and account.
    // Why? Initializes everything in one go.
    Customer(string user, string pass, int accNo, AccountType accType)
        : account(accNo, accType) {
        username = user;
        password = pass;
    }

    // Getters and login check.
    // Why? Provides controlled access to data.
    string getUsername() { return username; }
    bool login(string user, string pass) { return (username == user && password == pass); }
    Account& getAccount() { return account; }
};

/* ================= MAIN BANK SYSTEM =================
   The heart of the program: Handles menus, registration, login, and operations.
   Why a main function? It's the entry point where everything starts.
*/
int main() {
    vector<Customer> customers;  // List of all customers.
    int choice;
    int accountCounter = 1001;  // Auto-incrementing account numbers.

    // Admin credentials (hardcoded for simplicity— in a real system, this would be secure).
    const string adminUser = "admin";
    const string adminPass = "admin123";

    while (true) {
        cout << "\n===== ADVANCED BANKING SYSTEM =====\n";
        cout << "1. Register\n2. Login\n3. Admin Login\n4. Exit\nChoose: ";
        cin >> choice;

        // Input validation: If invalid, clear and retry.
        if (cin.fail()) {
            cin.clear();  // Clear error flag.
            cin.ignore(numeric_limits<streamsize>::max(), '\n');  // Ignore bad input.
            cout << "❌ Invalid input. Please enter a number.\n";
            continue;
        }

        if (choice == 1) {  // Registration.
            string user, pass;
            int typeChoice;
            cout << "Enter username: ";
            cin >> user;
            // Check for duplicates.
            bool exists = false;
            for (auto &c : customers) {
                if (c.getUsername() == user) {
                    exists = true;
                    break;
                }
            }
            if (exists) {
                cout << "❌ Username already taken.\n";
                continue;
            }
            cout << "Enter password: ";
            cin >> pass;
            cout << "Account type (1. Savings, 2. Checking): ";
            cin >> typeChoice;
            AccountType type = (typeChoice == 1) ? SAVINGS : CHECKING;
            customers.push_back(Customer(user, pass, accountCounter++, type));
            cout << "✅ Registration successful. Account Number: " << accountCounter - 1 << "\n";
        }

        else if (choice == 2) {  // User login.
            string user, pass;
            cout << "Username: ";
            cin >> user;
            cout << "Password: ";
            cin >> pass;

            bool found = false;
            for (auto &c : customers) {
                if (c.login(user, pass)) {
                    found = true;
                    cout << "✅ Login successful.\n";

                    int op;
                    while (true) {
                        cout << "\n--- ACCOUNT MENU ---\n";
                        cout << "1. Deposit\n2. Withdraw\n3. Transfer\n4. Balance\n5. Transactions\n6. Calculate Interest\n7. Logout\nChoose: ";
                        cin >> op;
                        if (cin.fail()) {
                            cin.clear();
                            cin.ignore(numeric_limits<streamsize>::max(), '\n');
                            cout << "❌ Invalid input.\n";
                            continue;
                        }

                        if (op == 1) {
                            double amt;
                            cout << "Amount: ";
                            cin >> amt;
                            if (cin.fail()) {
                                cin.clear();
                                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                                cout << "❌ Invalid amount.\n";
                            } else {
                                c.getAccount().deposit(amt);
                            }
                        }
                        else if (op == 2) {
                            double amt;
                            cout << "Amount: ";
                            cin >> amt;
                            if (cin.fail()) {
                                cin.clear();
                                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                                cout << "❌ Invalid amount.\n";
                            } else {
                                c.getAccount().withdraw(amt);
                            }
                        }
                        else if (op == 3) {
                            int accNo;
                            double amt;
                            cout << "Receiver Account No: ";
                            cin >> accNo;
                            cout << "Amount: ";
                            cin >> amt;
                            if (cin.fail()) {
                                cin.clear();
                                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                                cout << "❌ Invalid input.\n";
                            } else {
                                bool sent = false;
                                for (auto &r : customers) {
                                    if (r.getAccount().getAccountNumber() == accNo) {
                                        c.getAccount().transfer(r.getAccount(), amt);
                                        sent = true;
                                        break;
                                    }
                                }
                                if (!sent) cout << "❌ Account not found.\n";
                            }
                        }
                        else if (op == 4) {
                            cout << "Balance: ₹" << fixed << setprecision(2) << c.getAccount().getBalance() << "\n";
                        }
                        else if (op == 5) {
                            c.getAccount().showTransactions();
                        }
                        else if (op == 6) {
                            c.getAccount().calculateInterest();
                        }
                        else if (op == 7) {
                            cout << "🔒 Logged out.\n";
                            break;
                        }
                        else {
                            cout << "❌ Invalid option.\n";
                        }
                    }
                    break;
                }
            }
            if (!found) cout << "❌ Invalid credentials.\n";
        }

        else if (choice == 3) {  // Admin login for overview.
            string user, pass;
            cout << "Admin Username: ";
            cin >> user;
            cout << "Admin Password: ";
            cin >> pass;
            if (user == adminUser && pass == adminPass) {
                cout << "✅ Admin login successful.\n";
                cout << "\n--- ALL ACCOUNTS ---\n";
                for (auto &c : customers) {
                    cout << "Username: " << c.getUsername() << " | Account: " << c.getAccount().getAccountNumber()
                        << " | Balance: ₹" << fixed << setprecision(2) << c.getAccount().getBalance()
                        << " | Type: " << (c.getAccount().getType() == SAVINGS ? "Savings" : "Checking") << "\n";
                }
            } else {
                cout << "❌ Invalid admin credentials.\n";
            }
        }

        else if (choice == 4) {
            cout << "See you again soon !\n";
            break;
        }
        else {
            cout << "❌ Invalid choice.\n";
        }
    }
    return 0;

}
// End of the code 
