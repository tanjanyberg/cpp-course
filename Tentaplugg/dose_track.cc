#include <iostream>
#include <vector>
//#include <algorithm>
//#include <iterator>

using namespace std;

int main()
{
    int medicine_amount{};
    int hours{};
    int dosage{};
    int rest{};

    cout << "\n" << "Welcome to dose track!" << "\n" << endl;

    cout << "What is the total amount of medicine (in gram)? " << flush;

    cin >> medicine_amount; 

    cout << "Over how many hours do you want to take the medicine? " << flush;

    cin >> hours;

    dosage = medicine_amount/hours;
    rest = medicine_amount % hours;
    vector <int> dose(hours, dosage);

    if(rest > 0)
    {
        for(int i{0} ; rest > 0 ; i++)
        {
            dose[i]++;
            rest--;
        }
    }

    cout << "The dosage is: ";
        for (long unsigned int i{0}; i < dose.size(); i++)
        cout << dose[i] << " ";

    cout << endl;

return 0;
}


