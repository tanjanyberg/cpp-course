#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
using namespace std;

//Comment: Initializing an ifstream with the textfile opens the file
//automatically. For example: ifstream file{"test_1.txt"};

int main() {

  string const fileName{"test_1.txt"};


  string longestWord{};
  string shortestWord{};
  string word{};
  
  ifstream file{};
  int wordCount{};
  int totalCharacters{};

  file.open(fileName);

  while (file >> word)
    {
      if (word.length() > longestWord.length())
	{
	  longestWord = word;
	}

      if (word.length() < shortestWord.length() || shortestWord == "")
	{
	  shortestWord = word;
	}
      
      wordCount++;
      totalCharacters += word.length();
    }
  
  file.close();

  cout << "There are " << wordCount << " words in the file." << endl;
  cout << "The shortest word was \"" << shortestWord << "\" with " << shortestWord.length() << " character(s)." << endl;
  cout << "The longest word was \"" << longestWord << "\" with " << longestWord.length() << " character(s)." << endl;
  cout << "The average length was " << setprecision(2) << fixed << static_cast<float>(totalCharacters)/static_cast<float>(wordCount) << " character(s)." << endl;
  
    
 
 

  return 0;
}
