#include <iostream>
#include <iomanip>
using namespace std;

//TODO: Complementary work needed. in this lab, you are supposed to
//use the iomanip library when printing out multiple characters.

//TODO: Complementary work needed, 1-15: Use cerr for error output

//Comment: Infinite loops are generally not used in this way in
//C++. Instead, appropriate loop or condition should be used. For
//example, since you always want to get at least one input, a do while
//could have been used.

//TODO: Complementary work needed, 4-3: Do not repeat sticky
//manipulators with permanent effect. For example, setprecision,
//fixed, left, right, etc (not setw). Looping is considered repeating.

//TODO: Complementary work needed, use operator chaining whenever
//possible. For example:
//cout << thing1
//     << thing2;
int main()
{

  //declaring variables to be used.
  float firstPrice{};
  float lastPrice{};
  float step{};
  float vat{};


  cout << setprecision(2) << fixed;
  //getting user input; no upper bound (neccessary??)
  cout << "INPUT PART\n" << setw(10) << setfill('=') << "" << endl;
  
  while (true)
    {
  cout << "Enter first price: " << flush;
  cin >> firstPrice;
  
  if (firstPrice < 0.0)
    {
    cerr << "ERROR: First price must be at least 0 (zero) SEK" << endl;
  }
  else
    {
    break;
    }
  }

  while (true)
    {
  cout << "Enter last price : " << flush;
  cin >> lastPrice;
  
   if (lastPrice <= firstPrice)
     {
     cerr << "ERROR: Last price must be at least " << firstPrice + 0.01 << " SEK" << endl;
  }
   else
     {
    break;
    }
  }
  
  while (true)
    {
  cout << "Enter stride     : " << flush;
  cin >> step;
  
 if (step < 0.1)
   {
   cerr << "ERROR: Stride must be at least 0.1 (you entered " << step << ')' <<endl;
  }
 else
   {
    break;
    }
  }
  
  while (true)
    {
  cout << "Enter tax percent: " << flush;
  cin >> vat;
  
   if (vat < 0.0)
     {
    cerr << "ERROR: Tax percent must be at least 0" << endl;
  }
   else
     {
    break;
    }
  }
  
cout << endl;
  //tax table header
  cout << "TAX TABLE\n" << setw(10) << "\n" 
       << setfill(' ') << setw(12) << "Price" << setw(15) << "Tax" << setw(24) << "Price with tax\n"
       << setw(50) << setfill('-') << "" << setfill(' ') << endl;

  //tax table
  for (int counter{}; counter <= static_cast<int>((lastPrice-firstPrice)/step); counter++)
    {
      float const tempFirstPrice{firstPrice + counter*step};
      cout << setw(12) <<  tempFirstPrice
           << setw(15) <<  tempFirstPrice * vat/100.0
           << setw(23) <<  tempFirstPrice*(1.0 + vat/100.0) << endl;
    }

  
}
