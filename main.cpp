#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct Transaction {
    int id;
    string date;
    string category;
    string type; // Income or Expense
    float amount;
};

Transaction t;
fstream file;

// Function declarations
void addTransaction();
void viewTransactions();
void showSummary();
void filterByCategory();
void filterByDate();
void deleteTransaction();
void editTransaction();

int main() {
    int choice;

    while (true) {
        cout << "\n========== PERSONAL FINANCE MANAGER ==========\n";
        cout << "1. Add Transaction\n";
        cout << "2. View All Transactions\n";
        cout << "3. Filter by Category\n";
        cout << "4. Filter by Date\n";
        cout << "5. Edit Transaction\n";
        cout << "6. Delete Transaction\n";
        cout << "7. Show Summary\n";
        cout << "8. Exit\n";
        cout << "==============================================\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addTransaction(); break;
            case 2: viewTransactions(); break;
            case 3: filterByCategory(); break;
            case 4: filterByDate(); break;
            case 5: editTransaction(); break;
            case 6: deleteTransaction(); break;
            case 7: showSummary(); break;
            case 8: cout << "Exiting... Thank you!\n"; return 0;
            default: cout << "Invalid choice! Try again.\n";
        }
    }
}

// Function to add new transaction
void addTransaction() {
    file.open("finance.txt", ios::app);

    cout << "\nEnter Transaction ID: ";
    cin >> t.id;
    cout << "Enter Date (DD-MM-YYYY): ";
    cin >> t.date;
    cout << "Enter Category (Food/Transport/Rent/Shopping/Bills/Others): ";
    cin >> t.category;
    cout << "Enter Type (Income/Expense): ";
    cin >> t.type;
    cout << "Enter Amount: ";
    cin >> t.amount;

    file << t.id << " " << t.date << " " << t.category << " " << t.type << " " << t.amount << endl;
    file.close();

    cout << "\nTransaction Added Successfully!\n";
}

// Function to view all transactions
void viewTransactions() {
    file.open("finance.txt", ios::in);
    if (!file) {
        cout << "\nNo record found!\n";
        return;
    }

    cout << "\n------ All Transactions ------\n";
    cout << "ID\tDate\t\tCategory\tType\t\tAmount\n";
    cout << "---------------------------------------------\n";

    while (file >> t.id >> t.date >> t.category >> t.type >> t.amount) {
        cout << t.id << "\t" << t.date << "\t" << t.category << "\t\t" 
             << t.type << "\t\t" << t.amount << endl;
    }

    file.close();
}

// Function to filter by category
void filterByCategory() {
    string cat;
    bool found = false;
    cout << "\nEnter category to search: ";
    cin >> cat;

    file.open("finance.txt", ios::in);
    cout << "\nTransactions in category: " << cat << "\n";
    while (file >> t.id >> t.date >> t.category >> t.type >> t.amount) {
        if (t.category == cat) {
            cout << t.id << " " << t.date << " " << t.type << " " << t.amount << endl;
            found = true;
        }
    }
    file.close();

    if (!found) cout << "No transactions found for this category.\n";
}

// Function to filter by date
void filterByDate() {
    string d;
    bool found = false;
    cout << "\nEnter date (DD-MM-YYYY): ";
    cin >> d;

    file.open("finance.txt", ios::in);
    cout << "\nTransactions on date: " << d << "\n";
    while (file >> t.id >> t.date >> t.category >> t.type >> t.amount) {
        if (t.date == d) {
            cout << t.id << " " << t.category << " " << t.type << " " << t.amount << endl;
            found = true;
        }
    }
    file.close();

    if (!found) cout << "No transactions found for this date.\n";
}

// Function to edit a transaction
void editTransaction() {
    fstream temp;
    int id, found = 0;
    cout << "\nEnter Transaction ID to edit: ";
    cin >> id;

    file.open("finance.txt", ios::in);
    temp.open("temp.txt", ios::out);

    while (file >> t.id >> t.date >> t.category >> t.type >> t.amount) {
        if (t.id == id) {
            found = 1;
            cout << "Enter new Date: ";
            cin >> t.date;
            cout << "Enter new Category: ";
            cin >> t.category;
            cout << "Enter new Type: ";
            cin >> t.type;
            cout << "Enter new Amount: ";
            cin >> t.amount;
        }
        temp << t.id << " " << t.date << " " << t.category << " " 
             << t.type << " " << t.amount << endl;
    }

    file.close();
    temp.close();
    remove("finance.txt");
    rename("temp.txt", "finance.txt");

    if (found)
        cout << "Transaction updated successfully!\n";
    else
        cout << "Transaction not found!\n";
}

// Function to delete a transaction
void deleteTransaction() {
    fstream temp;
    int id, found = 0;
    cout << "\nEnter Transaction ID to delete: ";
    cin >> id;

    file.open("finance.txt", ios::in);
    temp.open("temp.txt", ios::out);

    while (file >> t.id >> t.date >> t.category >> t.type >> t.amount) {
        if (t.id != id) {
            temp << t.id << " " << t.date << " " << t.category << " "
                 << t.type << " " << t.amount << endl;
        } else {
            found = 1;
        }
    }

    file.close();
    temp.close();
    remove("finance.txt");
    rename("temp.txt", "finance.txt");

    if (found)
        cout << "Transaction deleted successfully!\n";
    else
        cout << "Transaction not found!\n";
}

// Function to show summary
void showSummary() {
    float totalIncome = 0, totalExpense = 0;
    file.open("finance.txt", ios::in);

    while (file >> t.id >> t.date >> t.category >> t.type >> t.amount) {
        if (t.type == "Income")
            totalIncome += t.amount;
        else if (t.type == "Expense")
            totalExpense += t.amount;
    }
    file.close();

    cout << "\n--------- Monthly Summary ---------\n";
    cout << "Total Income  : " << totalIncome << endl;
    cout << "Total Expense : " << totalExpense << endl;
    cout << "Savings       : " << totalIncome - totalExpense << endl;
}
