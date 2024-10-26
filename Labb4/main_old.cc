#include "component.h"
#include "connection.h"
#include "circuit.h"
#include "battery.h"
#include "resistor.h"
#include "capacitor.h"

#include <iostream>
#include <stdexcept>
#include <vector> 

using namespace std;

//TODO: Your error message for wrong number of arguments is very nice, but
//      instead of throwing an exception to abort the program you should use
//      return n, where n is an integer != 0, meaning the program returned
//      unsuccessfully.

//TODO: Use try/catch to catch bad inputs, for example if the user inputs a
//      a string instead of an integer.

//COMMENT: Nice to see you built a circuit class! :D

//COMMENT: If your get_voltage was able to return a negative voltage you could
//         use that to shorten simulate() in capacitor and resistor by removing
//         the if-statements! HINT: a += -2 is the same thing as a -= 2

int main(int argc, char **argv) //Handles command line input $ ./a.out <iterations> <number of lines> <interval>
{

  // if (argc != 5)
//     throw invalid_argument{"Number of arguments too few! Should be ./a.out <number of iterations> 
// <number of lines printed> <interval> <battery voltage>"};

  try //try block
    {
      if (argc !=5)
	{
	  throw 999; //int exception
	}
      
      vector<string> args { argv, argv + argc };
      for (int i{1} ; i<argc ; i++)
	{
	  if (std::isdigit((args[i],1)) == 0)
	    {
	      throw "Not a number"; //string exception (char)
	    }   
	}
    }
  catch (int intException) //catch block for int exception
    {
      std::cerr << "\n Too few arguments!" << "\n Exception number: " << intException <<
	"\n Re-enter ./a.out <number of iterations> <number of lines printed> <interval> <battery voltage> \n" << std::endl;
         
    }
  catch (char const* strException) //catch block for string exception
    {
      std::cerr << "\n Exception: " << strException <<
	"\n Re-enter: ./a.out <number of iterations> <number of lines printed> <interval> <battery voltage> \n " << std::endl;
    }
  
  int no_of_iterations{stoi(argv[1])};
  int no_of_prints{stoi(argv[2])};
  double interval{stod(argv[3])};
  double battery_voltage{stod(argv[4])};

  {
    Connection p, r124, r23, n;
    Circuit circuit{};
    circuit.add(new Battery{"Bat", battery_voltage, n, p});
    circuit.add(new Resistor{"R1", 6.0, p, r124});
    circuit.add(new Resistor{"R2", 4.0, r124, r23});
    circuit.add(new Resistor{"R3", 8.0, r23, n});
    circuit.add(new Resistor{"R4", 12.0, r124, n});
    circuit.simulate(no_of_iterations, no_of_prints, interval);
  }

  std::cout << '\n'
            << std::endl;

  {
    Connection p, l, r, n;
    Circuit circuit{};
    circuit.add(new Battery{"Bat", battery_voltage, n, p});
    circuit.add(new Resistor{"R1", 150.0, p, l});
    circuit.add(new Resistor{"R2", 50.0, p, r});
    circuit.add(new Resistor{"R3", 100.0, l, r});
    circuit.add(new Resistor{"R4", 300.0, l, n});
    circuit.add(new Resistor{"R5", 250.0, r, n});
    circuit.simulate(no_of_iterations, no_of_prints, interval);
  }

  //~Circuit deallokerar alla komponenter i vector

  std::cout << '\n'
            << std::endl;

  Connection p, l, r, n;
  Circuit circuit{};
  circuit.add(new Battery{"Bat", battery_voltage, n, p});
  circuit.add(new Resistor{"R1", 150.0, p, l});
  circuit.add(new Resistor{"R2", 50.0, p, r});
  circuit.add(new Capacitor{"C3", 1.0, l, r});
  circuit.add(new Resistor{"R4", 300.0, l, n});
  circuit.add(new Capacitor{"C5", 0.75, r, n});
  circuit.simulate(no_of_iterations, no_of_prints, interval);

  return 0;
}
