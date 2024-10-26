#include "editor.h"

#include <iostream>
#include <fstream>
#include <algorithm>
#include <iterator>
#include <exception>

using namespace std;
//TODO: --substitute=This should replaces "This" with "This". Make sure the   
//user can tell that they have used the substitute command in an unintended w\
ay.  
int main(int argc, char **argv) //char** är en "C-String"; en array av pekare till en array av char.
{
    //open file and read words from argv[1] (file_name)
    ifstream file{argv[1]};

    if (file.fail())
    {
        cerr << "No file named '" << argv[1] << "' found." << endl;
        return 1;
    } 
    
    //Place remaining arguments into container arguments
    vector<string> arguments{};
    copy(argv + 2, argv + argc, back_inserter(arguments));

    //Read all words from file into "text"
    vector<string> text{};
    copy(istream_iterator<string>(file), istream_iterator<string>(), back_inserter(text));


    //vector of pairs to keep order intact
    //COMMENT: Calling a vector "argument_map" is a little confusing.
    vector<pair<string, string>> argument_map{};

    //Split arguments into argument and parameter
    for_each(begin(arguments), end(arguments), [&argument_map](string argument) {
        long unsigned int equal_position{argument.find('=')};
        if (equal_position < argument.size() || equal_position > 0)
        {
            argument_map.push_back(make_pair(argument.substr(0, equal_position), argument.substr(equal_position + 1)));
        }
        else
        {
            argument_map.push_back(make_pair(argument.substr(0, equal_position), ""));
        }
    });

    //iterate through arguments to find what args have been requested by user, and call 
    //appropriate function. if unsupported arg found, throw invalid_argument
    try
    { 
        for_each(begin(argument_map), end(argument_map), [&text](pair<string, string> key_value_pair) {

            string key{key_value_pair.first};
            string value{key_value_pair.second};

            if (key == "--print")
            {
                print(text);
            }
            else if (key == "--frequency")
            {
                print_frequency(text);
            }
            else if (key == "--table")
            {
                print_table(text);
            }
            else if (key == "--substitute")
            {
                substitute(text,value); 
            }
            else if (key == "--remove")
            {
                remove(text, value);
            }
            else  
            {
                throw invalid_argument("No argument named '" + key + "' found."); 
            } 
        });

    }
    catch (invalid_argument &e)
    {
        cerr << e.what() << endl;
        return 1;
    }   

    return 0;
}
