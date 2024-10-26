#include <iostream>
#include "list.h"


List::List() : first{}, m_size{} //default constructor
{
}


List::~List()  //deconstructor
{
  remove_all();
}


//  O(n³)(???) in this. Faster if 'other' could copy itself and then return
// copy.
List::List(List const& other) : first{}, m_size{} //copy constructor
{
  std::cout << "Entered copy constructor!" << std::endl;
  for (int counter{0}; counter < other.size(); ++counter) //O(n)
    {
      insert_helper(other.at(counter),first); // O(n) or O(n²)
      //List tmp_list{my_list},
      //tänker oss att vi står i tmp_list och kopierar my_list
      //element för element till tmp_list av datatypen List
    }
      
}

List::List(List && other) : first{other.first}, m_size{other.m_size}  //move constructor
{
  std::cout << "Entered move constructor!" << std::endl;
  other.first = nullptr;
}


List& List::operator=(List const& other) //copy-assignment operator
{
  std::cout << "Entered copy operator!" << std::endl;
  remove_all();
  for (int counter{0}; counter < other.size(); ++counter)
    {
      insert_helper(other.at(counter),first);
    }
  
  return *this;
}

List& List::operator=(List && other)  //move-assignment operator
{
  std::cout << "Entered move operator!" << std::endl;
  remove_all();
  first = other.first;
  m_size = other.m_size;

  other.first = nullptr;

  return *this;
}

void List::remove(int const dataToRemove)
{
  remove_helper(dataToRemove, first); 
}

void List::remove_helper(int const dataToRemove, Node* & current)
{
  if (current != nullptr)
    {
      if (current -> data > dataToRemove)
	{
	  return;
	}
      else if (current -> data < dataToRemove)
	{
	  remove_helper(dataToRemove, current-> next);
	}
      else
	{
	  Node* nodeToRemove{current};
	  current = current-> next;
	  delete nodeToRemove;
	  --m_size;
	}
    }
  
}

void List::remove_all()
{
  remove_all_helper(first);
  first = nullptr;
  
}

void List::remove_all_helper(Node* & current)
{
  if (current == nullptr)
    {
      return;
    }
  
  remove_all_helper(current-> next);
  delete current;
  --m_size;


}

void List::insert (int const dataToInsert)
{
  insert_helper(dataToInsert, first);
}


void List::insert_helper(int const dataToInsert, Node* & current)
{
  if( current == nullptr || current-> data > dataToInsert ) //allows duplicates
    {
      current = new Node{dataToInsert, current};
      ++m_size;
    }

  else 
    {
      insert_helper(dataToInsert, current-> next);
    }
}

int List::at(int index) const
{
  if (index >= 0 && index < m_size)
    {
      Node* tmp{first};
      for (int counter{0}; counter < index; ++counter)
	{
	  tmp = tmp-> next;
	}
      return tmp-> data;
      
    }
  return 0;
}

//recursive printing, help function, private to list.cc
void List::print_helper(Node* const  node) const
{
  if (node != nullptr)
    {
      std::cout << " -> " << node-> data;
      print_helper(node-> next);
    }
  
}

void List::print() const
{

  if(!is_empty()) 
    {
      std::cout << "First:";
      print_helper(first);
      std::cout << std::endl;
    }
  else {
    std::cout << "Empty" << std::endl;
  }
  
}

bool List::is_empty() const
{
  return first == nullptr;
}

int List::size() const
{
  return m_size;
}
