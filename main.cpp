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

    return 0;
}