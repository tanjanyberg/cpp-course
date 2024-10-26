#include "circuit.h"
#include <iomanip>
#include <iostream>

Circuit::Circuit() : circuit{}
{
}

Circuit::~Circuit()
{
  for (Component* comp : circuit)
    {
      delete comp;
    }
}


void Circuit::simulate(int iterations, int print_diff, double interval)
{
  int printerval{iterations/print_diff};

  print_header();
  
  std::cout  << std::setprecision(2)
	     <<std::setfill(' ') << std::fixed;
  
  for (int i{1}; i <= iterations; i++)
    {
      
      for (Component* comp : circuit)
	{
	  comp -> simulate(interval);
	  if ( i % printerval == 0)
	    {
	      std::cout << std::setw(6) << comp -> get_voltage()
			<< std::setw(6) << comp -> get_current();
	    }
	}
      
      if ( i % printerval == 0)
	{
	  std::cout << std::endl;
	}
    }
}


void Circuit::add(Component* comp_to_push)
{
  circuit.push_back(comp_to_push);
}



void Circuit::print_header() const
{
  for (Component* comp : circuit)
    {
      std::cout << std::setw(12) << std::setfill(' ') << comp -> get_name();
    }
   
  std::cout << std::endl;
   
  for (long unsigned int x{}; x < circuit.size(); x++)
    {
      std::cout << "  Volt  Curr";
    }
    
  std::cout << std::endl;
}
