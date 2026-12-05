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
};
int main()
{
    ATM myATM(6);

    myATM.initializeCassettes();

    int amount;

    cout << "Enter withdrawal amount: ";
    cin >> amount;

    try
    {
        myATM.withdrawMoney(amount);
    }
    catch(exception& e)
    {
        cout << "\nERROR: " << e.what() << endl;
    }

    myATM.displayCash();

    return 0;
}