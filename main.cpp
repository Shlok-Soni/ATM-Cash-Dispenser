#include <iostream>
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
};
int main()
{
    ATM myATM(6);

    myATM.initializeCassettes();

    myATM.displayCash();

    int amount;

    cout << "\nEnter withdrawal amount: ";
    cin >> amount;

    myATM.calculateWithdrawal(amount);

    return 0;
}