///CJ-Shay
///A00601182
///COSC_1437-001


#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <limits>

using namespace std;

class Transaction
{
private:
    int id;
    string date;
    string category;
    string description;
    double amount;
    bool income;

public:
    Transaction()
    {
        id = 0;
        date = "";
        category = "";
        description = "";
        amount = 0.0;
        income = true;
    }

    Transaction(
        int newId,
        string newDate,
        string newCategory,
        string newDescription,
        double newAmount,
        bool newIncome)
    {
        id = newId;
        date = newDate;
        category = newCategory;
        description = newDescription;
        amount = newAmount;
        income = newIncome;
    }

    int getId() const
    {
        return id;
    }

    string getDate() const
    {
        return date;
    }

    string getCategory() const
    {
        return category;
    }

    string getDescription() const
    {
        return description;
    }

    double getAmount() const
    {
        return amount;
    }

    bool isIncome() const
    {
        return income;
    }

    void setDate(string newDate)
    {
        date = newDate;
    }

    void setCategory(string newCategory)
    {
        category = newCategory;
    }

    void setDescription(string newDescription)
    {
        description = newDescription;
    }

    void setAmount(double newAmount)
    {
        amount = newAmount;
    }

    void setIncome(bool newIncome)
    {
        income = newIncome;
    }

    void display() const
    {
        cout << left
            << setw(6) << id
            << setw(15) << date
            << setw(15) << category
            << setw(25) << description
            << setw(12) << fixed << setprecision(2) << amount;

        if (income)
        {
            cout << "Income";
        }
        else
        {
            cout << "Expense";
        }

        cout << endl;
    }

    void saveToFile(ofstream& file)
    {
        file << id << endl;
        file << date << endl;
        file << category << endl;
        file << description << endl;
        file << amount << endl;
        file << income << endl;
    }
};

class FinanceTracker
{
private:
    vector<Transaction> transactions;
    int nextId;

public:
    FinanceTracker()
    {
        nextId = 1;
    }

    void clearInput()
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    void pause()
    {
        cout << "\nPress ENTER to continue...";
        cin.ignore();
        cin.get();
    }

    void addIncome()
    {
        string date;
        string category;
        string description;
        double amount;

        cout << "\n=== ADD INCOME ===\n";

        cin.ignore();

        cout << "Enter date (MM/DD/YYYY): ";
        getline(cin, date);

        cout << "Enter category: ";
        getline(cin, category);

        cout << "Enter description: ";
        getline(cin, description);

        cout << "Enter amount: $";
        cin >> amount;

        while (cin.fail() || amount < 0)
        {
            clearInput();

            cout << "Invalid amount. Try again: $";
            cin >> amount;
        }

        Transaction newTransaction(
            nextId,
            date,
            category,
            description,
            amount,
            true);

        transactions.push_back(newTransaction);

        nextId++;

        cout << "\nIncome added successfully.\n";
    }

    void addExpense()
    {
        string date;
        string category;
        string description;
        double amount;

        cout << "\n=== ADD EXPENSE ===\n";

        cin.ignore();

        cout << "Enter date (MM/DD/YYYY): ";
        getline(cin, date);

        cout << "Enter category: ";
        getline(cin, category);

        cout << "Enter description: ";
        getline(cin, description);

        cout << "Enter amount: $";
        cin >> amount;

        while (cin.fail() || amount < 0)
        {
            clearInput();

            cout << "Invalid amount. Try again: $";
            cin >> amount;
        }

        Transaction newTransaction(
            nextId,
            date,
            category,
            description,
            amount,
            false);

        transactions.push_back(newTransaction);

        nextId++;

        cout << "\nExpense added successfully.\n";
    }

    void displayAllTransactions()
    {
        cout << "\n=== ALL TRANSACTIONS ===\n";

        if (transactions.empty())
        {
            cout << "No transactions available.\n";
            return;
        }

        cout << left
            << setw(6) << "ID"
            << setw(15) << "Date"
            << setw(15) << "Category"
            << setw(25) << "Description"
            << setw(12) << "Amount"
            << "Type" << endl;

        cout << string(80, '-') << endl;

        for (const Transaction& t : transactions)
        {
            t.display();
        }
    }

    double calculateBalance()
    {
        double balance = 0.0;

        for (const Transaction& t : transactions)
        {
            if (t.isIncome())
            {
                balance += t.getAmount();
            }
            else
            {
                balance -= t.getAmount();
            }
        }

        return balance;
    }

    void showBalance()
    {
        double balance = calculateBalance();

        cout << fixed << setprecision(2);

        cout << "\n=== CURRENT BALANCE ===\n";
        cout << "Balance: $" << balance << endl;
    }

    void deleteTransaction()
    {
        int id;
        bool found = false;

        cout << "\n=== DELETE TRANSACTION ===\n";

        cout << "Enter transaction ID: ";
        cin >> id;

        for (int i = 0; i < transactions.size(); i++)
        {
            if (transactions[i].getId() == id)
            {
                transactions.erase(transactions.begin() + i);

                found = true;

                cout << "Transaction deleted.\n";

                break;
            }
        }

        if (!found)
        {
            cout << "Transaction not found.\n";
        }
    }

    void searchTransaction()
    {
        string keyword;
        bool found = false;

        cout << "\n=== SEARCH TRANSACTION ===\n";

        cin.ignore();

        cout << "Enter keyword: ";
        getline(cin, keyword);

        cout << left
            << setw(6) << "ID"
            << setw(15) << "Date"
            << setw(15) << "Category"
            << setw(25) << "Description"
            << setw(12) << "Amount"
            << "Type" << endl;

        cout << string(80, '-') << endl;

        for (const Transaction& t : transactions)
        {
            if (t.getCategory().find(keyword) != string::npos ||
                t.getDescription().find(keyword) != string::npos)
            {
                t.display();
                found = true;
            }
        }

        if (!found)
        {
            cout << "No matching transactions found.\n";
        }
    }

    void monthlyReport()
    {
        double incomeTotal = 0.0;
        double expenseTotal = 0.0;

        cout << "\n=== MONTHLY REPORT ===\n";

        for (const Transaction& t : transactions)
        {
            if (t.isIncome())
            {
                incomeTotal += t.getAmount();
            }
            else
            {
                expenseTotal += t.getAmount();
            }
        }

        cout << fixed << setprecision(2);

        cout << "Total Income:  $" << incomeTotal << endl;
        cout << "Total Expense: $" << expenseTotal << endl;
        cout << "Net Savings:   $" << incomeTotal - expenseTotal << endl;
    }

    void categoryReport()
    {
        cout << "\n=== CATEGORY REPORT ===\n";

        vector<string> categories;

        for (const Transaction& t : transactions)
        {
            bool exists = false;

            for (string c : categories)
            {
                if (c == t.getCategory())
                {
                    exists = true;
                }
            }

            if (!exists)
            {
                categories.push_back(t.getCategory());
            }
        }

        for (string category : categories)
        {
            double total = 0.0;

            for (const Transaction& t : transactions)
            {
                if (t.getCategory() == category)
                {
                    if (t.isIncome())
                    {
                        total += t.getAmount();
                    }
                    else
                    {
                        total -= t.getAmount();
                    }
                }
            }

            cout << setw(20) << left << category
                << "$" << fixed << setprecision(2)
                << total << endl;
        }
    }

    void sortTransactionsByAmount()
    {
        sort(
            transactions.begin(),
            transactions.end(),
            [](Transaction a, Transaction b)
            {
                return a.getAmount() < b.getAmount();
            });

        cout << "\nTransactions sorted by amount.\n";
    }

    void sortTransactionsByDate()
    {
        sort(
            transactions.begin(),
            transactions.end(),
            [](Transaction a, Transaction b)
            {
                return a.getDate() < b.getDate();
            });

        cout << "\nTransactions sorted by date.\n";
    }

    void editTransaction()
    {
        int id;
        bool found = false;

        cout << "\n=== EDIT TRANSACTION ===\n";

        cout << "Enter transaction ID: ";
        cin >> id;

        cin.ignore();

        for (Transaction& t : transactions)
        {
            if (t.getId() == id)
            {
                string date;
                string category;
                string description;
                double amount;

                cout << "Enter new date: ";
                getline(cin, date);

                cout << "Enter new category: ";
                getline(cin, category);

                cout << "Enter new description: ";
                getline(cin, description);

                cout << "Enter new amount: ";
                cin >> amount;

                while (cin.fail() || amount < 0)
                {
                    clearInput();

                    cout << "Invalid amount. Try again: ";
                    cin >> amount;
                }

                t.setDate(date);
                t.setCategory(category);
                t.setDescription(description);
                t.setAmount(amount);

                found = true;

                cout << "Transaction updated.\n";

                break;
            }
        }

        if (!found)
        {
            cout << "Transaction not found.\n";
        }
    }

    void saveData()
    {
        ofstream file("transactions.txt");

        if (!file)
        {
            cout << "Error saving file.\n";
            return;
        }

        file << transactions.size() << endl;

        for (Transaction& t : transactions)
        {
            t.saveToFile(file);
        }

        file.close();

        cout << "Data saved successfully.\n";
    }

    void loadData()
    {
        ifstream file("transactions.txt");

        if (!file)
        {
            cout << "No save file found.\n";
            return;
        }

        transactions.clear();

        int size;

        file >> size;

        file.ignore();

        for (int i = 0; i < size; i++)
        {
            int id;
            string date;
            string category;
            string description;
            double amount;
            bool income;

            file >> id;
            file.ignore();

            getline(file, date);
            getline(file, category);
            getline(file, description);

            file >> amount;
            file >> income;

            file.ignore();

            Transaction t(
                id,
                date,
                category,
                description,
                amount,
                income);

            transactions.push_back(t);

            if (id >= nextId)
            {
                nextId = id + 1;
            }
        }

        file.close();

        cout << "Data loaded successfully.\n";
    }

    void highestExpense()
    {
        double highest = 0.0;
        bool found = false;

        Transaction highestTransaction;

        for (const Transaction& t : transactions)
        {
            if (!t.isIncome())
            {
                if (t.getAmount() > highest)
                {
                    highest = t.getAmount();
                    highestTransaction = t;
                    found = true;
                }
            }
        }

        if (found)
        {
            cout << "\n=== HIGHEST EXPENSE ===\n";

            cout << left
                << setw(6) << "ID"
                << setw(15) << "Date"
                << setw(15) << "Category"
                << setw(25) << "Description"
                << setw(12) << "Amount"
                << "Type" << endl;

            cout << string(80, '-') << endl;

            highestTransaction.display();
        }
        else
        {
            cout << "No expenses found.\n";
        }
    }

    void incomeVsExpenseChart()
    {
        double income = 0.0;
        double expense = 0.0;

        for (const Transaction& t : transactions)
        {
            if (t.isIncome())
            {
                income += t.getAmount();
            }
            else
            {
                expense += t.getAmount();
            }
        }

        cout << "\n=== INCOME VS EXPENSE CHART ===\n";

        cout << "Income  : ";

        for (int i = 0; i < income / 100; i++)
        {
            cout << "|";
        }

        cout << " $" << income << endl;

        cout << "Expense : ";

        for (int i = 0; i < expense / 100; i++)
        {
            cout << "|";
        }

        cout << " $" << expense << endl;
    }

    void showMenu()
    {
        cout << "\n========================================\n";
        cout << "        PERSONAL FINANCE TRACKER\n";
        cout << "========================================\n";
        cout << "1. Add Income\n";
        cout << "2. Add Expense\n";
        cout << "3. View Transactions\n";
        cout << "4. Show Balance\n";
        cout << "5. Delete Transaction\n";
        cout << "6. Search Transactions\n";
        cout << "7. Monthly Report\n";
        cout << "8. Category Report\n";
        cout << "9. Sort by Amount\n";
        cout << "10. Sort by Date\n";
        cout << "11. Edit Transaction\n";
        cout << "12. Save Data\n";
        cout << "13. Load Data\n";
        cout << "14. Highest Expense\n";
        cout << "15. Income vs Expense Chart\n";
        cout << "16. Exit\n";
        cout << "========================================\n";
    }

    void run()
    {
        int choice;

        do
        {
            showMenu();

            cout << "Enter choice: ";
            cin >> choice;

            while (cin.fail())
            {
                clearInput();

                cout << "Invalid input. Enter again: ";
                cin >> choice;
            }

            switch (choice)
            {
            case 1:
                addIncome();
                break;

            case 2:
                addExpense();
                break;

            case 3:
                displayAllTransactions();
                break;

            case 4:
                showBalance();
                break;

            case 5:
                deleteTransaction();
                break;

            case 6:
                searchTransaction();
                break;

            case 7:
                monthlyReport();
                break;

            case 8:
                categoryReport();
                break;

            case 9:
                sortTransactionsByAmount();
                break;

            case 10:
                sortTransactionsByDate();
                break;

            case 11:
                editTransaction();
                break;

            case 12:
                saveData();
                break;

            case 13:
                loadData();
                break;

            case 14:
                highestExpense();
                break;

            case 15:
                incomeVsExpenseChart();
                break;

            case 16:
                cout << "Exiting program...\n";
                break;

            default:
                cout << "Invalid choice.\n";
            }

        } while (choice != 16);
    }
};

int main()
{
    FinanceTracker tracker;

    tracker.run();

    return 0;
}