#include <iostream>
#include <fstream>
#include <iomanip>

#include <vector>
#include <map>
#include <exception>

#include <string>
#include <algorithm>
#include <iterator>

//Del 2

#include <map>

using namespace std;


int main()
{
    //läsa in från terminalen
std::istream_iterator<int> it{cin};
std::istream_iterator<int> it_end{};

//läsa in från fil
std::ifstream file{"infile.txt"};



vector<int> numbers{};

//läs in första värdet till vektorn
//öka iteratorn
//jämföra med end

while (it != it_end)
{
numbers.push_back(*(it++));    
}
std::ostream_iterator<int> o_it{cout, ", "};
std::copy(it, it_end, back_inserter(numbers));
std::copy(begin(numbers), end(numbers), o_it);
std::cout << '\n'; 

std::copy_if(begin(numbers), end(numbers), o_it,
[/*wsaker du behöver skicka in i lambda funktion, alltid &o_it*/] (int i) {return i % 2 == 0;} );

//it++;
//*it;

int i{*it};
int u{*(++it)}; 

//del 2
std::map <string, int > m{};
m["hej"] = 2;
m["hej"]++; 
for_each(istream_it<string>cin{}, istream_iterator<string>{}, 
[&m] (string word)
{
    m[word]++; 
    //copy if for att få de unika orden 
}
);
//för map använd algoritmen for_each();
//ctrl+D representerar slutet av en fil vid inmatning (i linux)

}
