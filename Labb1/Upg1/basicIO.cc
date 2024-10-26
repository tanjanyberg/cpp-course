#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

//TODO: Complementary work needed, 5-1: Choose names to clearly              
//indicate you codes intention.                                              
                                                                             
//TODO: Complementary work needed, 4-3: Do not repeat sticky                 
//manipulators with permanent effect. For example, setprecision,             
//fixed, left, right, etc (not setw)                                       

int main()
{
  int intFromUser{};
  char charFromUser{};
  string stringFromUser{};
  double doubleFromUser{};

  cout << "Enter one integer: " << flush;
  cin >> intFromUser;
  cin.clear();
  cout << "You entered the number: " << intFromUser << '\n' << endl;
  cin.ignore(1000, '\n');


  
  cout << "Enter four integers: " << flush;
  cin >> intFromUser;
  cout << "You entered the numbers: " << intFromUser;
  cin >> intFromUser;
  cout << " " << intFromUser;
  
  cin >> intFromUser;
  cout << " " << intFromUser;
  
  cin >> intFromUser;
  cout << " " << intFromUser << '\n' << endl;
  

  
  cout << "Enter one integer and one real number: " << flush;
  cin >> intFromUser >> doubleFromUser;
  cout << "The real is: "    << setw(11) << setfill(' ') << setprecision(3) << fixed << doubleFromUser << endl;
  cout << "The integer is: " << setw(8)  << intFromUser << '\n' << endl;
  cin.ignore(1000, '\n');
  

  cout << "Enter one real and one integer number: " << flush;
  cin >> doubleFromUser >> intFromUser;
  cout << "The real is: "    << setw(11) << setfill('.')  << doubleFromUser << endl;
  cout << "The integer is: " << setw(8)  << intFromUser   << '\n' << endl;
  cin.ignore(1000, '\n');
  

  cout << "Enter a character: " << flush;
  cin >> charFromUser;
  cout << "You entered: " << charFromUser << '\n' << endl;
  cin.ignore(1000, '\n');

  
  cout << "Enter a word: " << flush;
  cin >> stringFromUser;
  cout << "The word '" << stringFromUser << "' has " << stringFromUser.length() << " character(s)."
       << '\n' << endl;
  

  cout << "Enter an integer and a word: " << flush;
  cin >> intFromUser >> stringFromUser;
  cout << "You entered '" << intFromUser << "' and '" << stringFromUser << "'.\n" << endl;
  cin.ignore(1000, '\n');
  

  cout << "Enter a character and a word: " << flush;
  cin >> charFromUser >> stringFromUser;
  cout << "You entered the string '" << stringFromUser << "' and the character '" << charFromUser <<
    "'.\n" << endl;
   cin.ignore(1000, '\n');
  

  cout << "Enter a word and a real number: " << flush;
  cin >> stringFromUser >> doubleFromUser;
  cout << "You entered \"" << stringFromUser << "\" and \"" << doubleFromUser << "\".\n" << endl;
  cin.ignore(1000, '\n');
 
  cout << "Enter a text-line: " << flush;
  getline(cin, stringFromUser);
  cout << "You entered: \"" << stringFromUser << "\"\n" << endl;
  
  cout << "Enter a second line of text: " << flush;
  getline(cin, stringFromUser);
  cout << "You entered: \"" << stringFromUser << "\"\n" << endl;
  

  cout << "Enter three words: " << flush;
  cin >> stringFromUser;
  cout << "You entered: '" << stringFromUser << ' ';
  cin >> stringFromUser;
  cout << stringFromUser << ' ';
  cin >> stringFromUser;
  cout << stringFromUser << "'\n" << endl;
  cin.ignore(1000, '\n');

  return 0;
  
}
