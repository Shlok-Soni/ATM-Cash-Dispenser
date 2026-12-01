#include <iostream>
using namespace std;

class Cassette
{
public:

    int denomination;
    int availableNotes;

    void display()
    {
        cout << "Denomination: " << denomination << endl;
        cout << "Available Notes: " << availableNotes << endl;
    }

    int getTotalCash()
    {
        return denomination * availableNotes;
    }
};

int main()
{
    Cassette c1;

    c1.denomination = 500;
    c1.availableNotes = 10;

    c1.display();

    cout << "Total Cash: Rs. " << c1.getTotalCash() << endl;

    return 0;
}