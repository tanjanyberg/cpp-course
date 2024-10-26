#include "editor.h"

#include <iostream>
#include <iomanip>
#include <algorithm>
#include <iterator>
#include <map>

using namespace std;


void print(std::vector<std::string> const &text)
{
copy(begin(text), end(text), ostream_iterator<std::string>{cout, " "});
cout << '\n' << endl;
} 

void count_words(vector<string> const& text, map<string, int> & word_count, long unsigned int& longest_word) 
{
    longest_word = 0;
    for_each(begin(text), end(text), [&word_count, &longest_word](string word) {
        word_count[word]++;

        if (word.size() > longest_word)  // while looping over all words, 
        //find longest word for printing table
        {
            longest_word = word.size();
            //COMMENT: There is a very suitable algorithm to find the longest 
            //word in a container, but this solution is also pretty neat...   
            //The algorithm is called max_element.  
        }
    });
}

void print_table(std::vector<std::string> const &text) 
{
    map<string, int> table_map{};
    long unsigned int word_length{}; 

    count_words(text, table_map, word_length);
    cout << setfill(' ');
    for_each(begin(table_map), end(table_map), [&word_length](pair<string, int> row) {

        cout << endl << setw(word_length+2) << left << row.first << right << row.second;
       
    });
     cout << '\n' << endl;
}

void print_frequency(std::vector<std::string> const &text) 
{
    map<string, int> frequency_map{};
    long unsigned int word_length{}; 

    count_words(text, frequency_map, word_length);

    vector<pair<string, int>> pairs_to_sort{begin(frequency_map), end(frequency_map)};

    sort(begin(pairs_to_sort), end(pairs_to_sort),
        [](pair<string, int> compare_a, pair<string,int> compare_b) 
        {
            return compare_a.second > compare_b.second;
        });
        //COMMENT: Indentation :O 
        cout << setfill(' ');
        for_each(begin(pairs_to_sort), end(pairs_to_sort), [&word_length](pair<string, int> row)
        {
        cout << endl << setw(word_length+2) << right << row.first << right << " " << row.second;
        });

        cout << '\n' << endl;
} 

void substitute(std::vector<std::string> &text, std::string const& substitute)
{
    long unsigned int plus_position{substitute.find('+')};

        if (substitute.find('+') != std::string::npos)
            {
            std::string old_word{substitute.substr(0, plus_position)}; 
            std::string new_word{substitute.substr(plus_position + 1)};
            
            if (new_word == "") 
            {
               remove(text, old_word);
            }
             else
            {
                std::replace(begin(text), end(text), old_word, new_word);
            }
         }
        else {
              throw invalid_argument("Input to substitute must be <word>+<word>");
            } 
} 

void remove(std::vector<std::string> &text, std::string const& word_to_remove) 
{
    text.erase(std::remove(begin(text), end(text), word_to_remove), end(text));
}