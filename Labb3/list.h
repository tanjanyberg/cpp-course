#ifndef LIST_H
#define LIST_H


class List
{
 
public:
  List();                   //default constructor
  ~List();                  //deconstructor
  List(List const& other); //copy constructor
  List(List && other);      //move constructor
  
  List& operator=(List const& other);//copy-assignment operator
  List& operator=(List && other);//move-assignment operator
   
  void remove(int const dataToRemove);
  void remove_all();
  void insert(int const dataToInsert);
  int at(int index) const; //skickas in (List* list, int index),
                           //allt ska vara oförändrat
  void print() const;
  bool is_empty() const;
  int size() const;

private:
  class Node
  {
  public:
    int data;
    Node* next;
  };

  
  Node* first;
  int m_size;
  
  
  void print_helper(Node* const node) const;
  void insert_helper(int const dataToInsert, Node* & current);
  void remove_helper(int const dataToRemove, Node* & current);
  void remove_all_helper(Node* & current);
  
};


#endif /*LIST_H*/
