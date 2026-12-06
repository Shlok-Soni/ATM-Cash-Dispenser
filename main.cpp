#include <iostream>
#include <stdexcept>
using namespace std;

class Cassette
{
public:

    int denomination;
    int availableNotes;

    Cassette()
    {
        denomination = 0;
        availableNotes = 0;
    }

    void display()
    {
        cout << "Denomination: " << denomination << endl;
        cout << "Available Notes: " << availableNotes << endl;
    }

};
class ATM
{
private:

    Cassette* cassettes;
    int totalCassettes;

public:

    ATM(int size)
    {
        totalCassettes = size;

        cassettes = new Cassette[totalCassettes];

        cout << "ATM Initialized Successfully!" << endl;
    }

    void initializeCassettes()
    {
        int denominations[] = {500, 200, 100, 50, 20, 10};

        int notes[] = {10, 15, 20, 10, 20, 30};

        for(int i = 0; i < totalCassettes; i++)
        {
            cassettes[i].denomination = denominations[i];

            cassettes[i].availableNotes = notes[i];
        }
    }

    void displayCash()
    {
        cout << "\n===== ATM CASH DETAILS =====\n";

        for(int i = 0; i < totalCassettes; i++)
        {
            cassettes[i].display();
            cout << "-------------------" << endl;
        }
    }
    void calculateWithdrawal(int amount)
{
    cout << "\n===== WITHDRAWAL DETAILS =====\n";

    for(int i = 0; i < totalCassettes; i++)
    {
        int notesRequired = amount / cassettes[i].denomination;

        if(notesRequired > cassettes[i].availableNotes)
        {
            notesRequired = cassettes[i].availableNotes;
        }

        if(notesRequired > 0)
        {
            cout << "Rs. " << cassettes[i].denomination
                 << " x " << notesRequired << endl;

            amount = amount - (notesRequired * cassettes[i].denomination);
        }
    }

    cout << "Remaining Amount: Rs. " << amount << endl;
}

    ~ATM()
    {
        delete[] cassettes;

        cout << "\nATM Memory Released!" << endl;
    }
    int getTotalCash()
{
    int total = 0;

    for(int i = 0; i < totalCassettes; i++)
    {
        total += cassettes[i].denomination *
                 cassettes[i].availableNotes;
    }

    return total;
}
void withdraw(int amount)
{
    if(amount <= 0)
    {
        throw invalid_argument("Invalid withdrawal amount!");
    }

    if(amount % 10 != 0)
    {
        throw invalid_argument("Amount must be a multiple of 10!");
    }

    if(amount > getTotalCash())
    {
        throw runtime_error("Insufficient ATM balance!");
    }

    cout << "\nProcessing withdrawal...\n";
}
void processWithdrawal(int amount)
{
    int* notesToDispense = new int[totalCassettes];

    int remainingAmount = amount;

    for(int i = 0; i < totalCassettes; i++)
    {
        notesToDispense[i] = 0;

        int required = remainingAmount /
                       cassettes[i].denomination;

        if(required > cassettes[i].availableNotes)
        {
            required = cassettes[i].availableNotes;
        }

        notesToDispense[i] = required;

        remainingAmount -= required *
                           cassettes[i].denomination;
    }

    if(remainingAmount != 0)
    {
        delete[] notesToDispense;

        throw runtime_error(
            "Exact amount cannot be dispensed!"
        );
    }

    cout << "\n===== CASH DISPENSED =====\n";

    for(int i = 0; i < totalCassettes; i++)
    {
        if(notesToDispense[i] > 0)
        {
            cout << "Rs. " << cassettes[i].denomination
                 << " x " << notesToDispense[i] << endl;

            cassettes[i].availableNotes -= notesToDispense[i];
        }
    }

    delete[] notesToDispense;

    cout << "\nWithdrawal Successful!\n";
}
void withdrawMoney(int amount)
{
    withdraw(amount);

    processWithdrawal(amount);
}
void depositMoney()
{
    int* depositNotes = new int[totalCassettes];

    cout << "\n===== CASH DEPOSIT =====\n";

    try
    {
        for(int i = 0; i < totalCassettes; i++)
        {
            cout << "Enter number of Rs. "
                 << cassettes[i].denomination
                 << " notes: ";

            cin >> depositNotes[i];

            if(cin.fail())
            {
                cin.clear();
                cin.ignore(1000, '\n');

                throw invalid_argument("Enter numbers only!");
            }

            if(depositNotes[i] < 0)
            {
                throw invalid_argument("Negative notes not allowed!");
            }
        }

        for(int i = 0; i < totalCassettes; i++)
        {
            cassettes[i].availableNotes += depositNotes[i];
        }

        cout << "\nDeposit Successful!\n";
    }
    catch(...)
    {
        delete[] depositNotes;
        throw;
    }

    delete[] depositNotes;
}
void cashStatusReport()
{
    cout << "\n========== ATM CASH REPORT ==========\n";

    cout << "Denomination\tAvailable Notes\tTotal\n";

    for(int i = 0; i < totalCassettes; i++)
    {
        int total = cassettes[i].denomination *
                    cassettes[i].availableNotes;

        cout << "Rs. " << cassettes[i].denomination
             << "\t\t"
             << cassettes[i].availableNotes
             << "\t\t"
             << total << endl;
    }

    cout << "-------------------------------------\n";

    cout << "Total ATM Balance: Rs. "
         << getTotalCash() << endl;

    cout << "=====================================\n";
}
};
int main()
{
    ATM myATM(6);

    myATM.initializeCassettes();

    int choice;

    do
    {
        cout << "\n======= ATM CASH DISPENSER =======\n";

        cout << "1. Display Available Cash\n";
        cout << "2. Withdraw Money\n";
        cout << "3. Deposit Money\n";
        cout << "4. Cash Status Report\n";
        cout << "5. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;
        if(cin.fail())
{
    cin.clear();
    cin.ignore(1000, '\n');

    cout << "Invalid input!\n";
    continue;
}

        try
        {
            switch(choice)
            {
                case 1:
                    myATM.displayCash();
                    break;

                case 2:
{
    int amount;

    cout << "Enter withdrawal amount: ";
    cin >> amount;

    if(cin.fail())
    {
        cin.clear();
        cin.ignore(1000, '\n');

        throw invalid_argument("Enter numbers only!");
    }

    myATM.withdrawMoney(amount);
    break;
}

                case 3:
                    myATM.depositMoney();
                    break;

                case 4:
                    myATM.cashStatusReport();
                    break;

                case 5:
                    cout << "Thank you for using our ATM!\n";
                    break;

                default:
                    cout << "Invalid choice!\n";
            }
        }
        catch(exception& e)
        {
            cout << "\nERROR: " << e.what() << endl;
        }

    } while(choice != 5);

    return 0;
}