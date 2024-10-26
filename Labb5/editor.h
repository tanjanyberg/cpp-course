#ifndef EDITOR_H
#define EDITOR_H

#include <vector>
#include <string>

void print(std::vector<std::string> const &text);
void print_table(std::vector<std::string> const &text); 
void print_frequency(std::vector<std::string> const &text);
void substitute(std::vector<std::string> &text, std::string const& substitue);
void remove(std::vector<std::string> &text, std::string const& word_to_remove);
#endif //EDITOR
