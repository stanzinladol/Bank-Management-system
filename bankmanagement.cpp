#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <limits>
#include <cstdio>
using namespace std;
class BankAccount
{
private:
    int accountNumber;
    string name;
    double balance;

    void writeRecord(ofstream &out)
    {
        out << accountNumber << "|" << name << "|" << balance << "\n";
    }

    bool readRecord(ifstream &in)
    {
        string line;
        if (!getline(in, line)) return false;
        if (line.empty()) return false;

        istringstream ss(line);
        string accStr, balStr;

        if (!getline(ss, accStr, '|')) return false;
        if (!getline(ss, name, '|')) return false;
        if (!getline(ss, balStr, '|')) return false;

        try
        {
            accountNumber = stoi(accStr);
            balance = stod(balStr);
        }
        catch (...)
        {
            return false;
        }
        return true;
    }

public:
    BankAccount()
    {
        accountNumber = 0;
        name = "";
        balance = 0.0;
    }

    void createAccount()
    {
        cout << "Enter Account Number: ";
        cin >> accountNumber;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (accountNumber <= 0)
        {
            cout << "Account number must be positive.\n";
            return;
        }
        ifstream check("bank.txt");
        BankAccount tmp;
        while (tmp.readRecord(check))
        {
            if (tmp.accountNumber == accountNumber)
            {
                cout << "Account number already exists. Please use a different number.\n";
                check.close();
                return;
            }
        }
        check.close();

        cout << "Enter Customer Name: ";
        getline(cin, name);

        if (name.empty())
        {
            cout << "Name cannot be empty.\n";
            return;
        }

        cout << "Enter Initial Deposit: ";
        while (!(cin >> balance))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a valid amount: ";
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (balance < 0)
        {
            cout << "Initial deposit cannot be negative.\n";
            return;
        }

        ofstream file("bank.txt", ios::app);
        if (!file.is_open())
        {
            cout << "Error: Could not open bank.txt for writing.\n";
            return;
        }
        writeRecord(file);
        file.close();

        cout << "\nAccount Created Successfully!\n";
    }

    void deposit()
    {
        int acc;
        double amount;

        cout << "Enter Account Number: ";
        while (!(cin >> acc))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a valid account number: ";
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        ifstream file("bank.txt");
        if (!file.is_open())
        {
            cout << "No accounts file found.\n";
            return;
        }

        ofstream temp("temp.txt");
        if (!temp.is_open())
        {
            cout << "Error: Could not create temporary file.\n";
            file.close();
            return;
        }

        bool found = false;
        BankAccount record;

        while (record.readRecord(file))
        {
            if (record.accountNumber == acc)
            {
                cout << "Enter Deposit Amount: ";
                while (!(cin >> amount))
                {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid input. Please enter a valid amount: ";
                }
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                if (amount <= 0)
                {
                    cout << "Deposit amount must be greater than zero.\n";
                }
                else
                {
                    record.balance += amount;
                    cout << "Money Deposited Successfully. New Balance: " << fixed << record.balance << "\n";
                }
                found = true;
            }
            record.writeRecord(temp);
        }

        file.close();
        temp.close();

        if (remove("bank.txt") != 0)
        {
            cout << "Error: Could not delete old file.\n";
            return;
        }

        if (rename("temp.txt", "bank.txt") != 0)
        {
            cout << "Error: Could not update bank file.\n";
            return;
        }

        if (!found)
            cout << "Account Not Found\n";
    }

    void withdraw()
    {
        int acc;
        double amount;

        cout << "Enter Account Number: ";
        while (!(cin >> acc))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a valid account number: ";
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        ifstream file("bank.txt");
        if (!file.is_open())
        {
            cout << "No accounts file found.\n";
            return;
        }

        ofstream temp("temp.txt");
        if (!temp.is_open())
        {
            cout << "Error: Could not create temporary file.\n";
            file.close();
            return;
        }

        bool found = false;
        BankAccount record;

        while (record.readRecord(file))
        {
            if (record.accountNumber == acc)
            {
                cout << "Enter Withdrawal Amount: ";
                while (!(cin >> amount))
                {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid input. Please enter a valid amount: ";
                }
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                if (amount <= 0)
                {
                    cout << "Withdrawal amount must be greater than zero.\n";
                }
                else if (amount <= record.balance)
                {
                    record.balance -= amount;
                    cout << "Withdrawal Successful. New Balance: " << fixed << record.balance << "\n";
                }
                else
                {
                    cout << "Insufficient Balance. Current Balance: " << fixed << record.balance << "\n";
                }
                found = true;
            }
            record.writeRecord(temp);
        }

        file.close();
        temp.close();

        if (remove("bank.txt") != 0)
        {
            cout << "Error: Could not delete old file.\n";
            return;
        }

        if (rename("temp.txt", "bank.txt") != 0)
        {
            cout << "Error: Could not update bank file.\n";
            return;
        }

        if (!found)
            cout << "Account Not Found\n";
    }

    void checkBalance()
    {
        int acc;

        cout << "Enter Account Number: ";
        while (!(cin >> acc))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a valid account number: ";
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        ifstream file("bank.txt");
        if (!file.is_open())
        {
            cout << "No accounts file found.\n";
            return;
        }

        bool found = false;
        BankAccount record;

        while (record.readRecord(file))
        {
            if (record.accountNumber == acc)
            {
                cout << "\n----------------------------------\n";
                cout << "Account Holder : " << record.name << "\n";
                cout << "Account Number : " << record.accountNumber << "\n";
                cout << "Balance        : " << fixed << record.balance << "\n";
                cout << "----------------------------------\n";
                found = true;
                break;
            }
        }

        file.close();

        if (!found)
            cout << "Account Not Found\n";
    }

    void display()
    {
        ifstream file("bank.txt");
        if (!file.is_open())
        {
            cout << "No accounts file found.\n";
            return;
        }

        bool any = false;
        BankAccount record;

        while (record.readRecord(file))
        {
            cout << "\n----------------------------------\n";
            cout << "Account Number : " << record.accountNumber << "\n";
            cout << "Name           : " << record.name << "\n";
            cout << "Balance        : " << fixed << record.balance << "\n";
            any = true;
        }

        file.close();

        if (!any)
            cout << "No accounts found.\n";
        else
            cout << "----------------------------------\n";
    }
};

int main()
{
    BankAccount bank;
    int choice;

    do
    {
        cout << "\n===== BANK MANAGEMENT SYSTEM =====\n";
        cout << "1. Create Account\n";
        cout << "2. Deposit Money\n";
        cout << "3. Withdraw Money\n";
        cout << "4. Check Balance\n";
        cout << "5. Display All Accounts\n";
        cout << "6. Exit\n";
        cout << "Enter Choice: ";

        while (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number: ";
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice)
        {
        case 1:
            bank.createAccount();
            break;
        case 2:
            bank.deposit();
            break;
        case 3:
            bank.withdraw();
            break;
        case 4:
            bank.checkBalance();
            break;
        case 5:
            bank.display();
            break;
        case 6:
            cout << "Thank you for using the Bank System. Goodbye!\n";
            break;
        default:
            cout << "Invalid Choice. Try again.\n";
        }

    } while (choice != 6);

    return 0;
}