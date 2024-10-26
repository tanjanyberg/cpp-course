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

int main(int argc, char **argv) //Handles command line input
//$ ./a.out <iterations> <number of lines> <interval>
{
  
  //smoke test: if incorrect amount of arguments are passed, return 1 immediately.
  //argv[0] if named differently (eg. g++ *.cc -o circ-sim to rename a.out to circ-sim)
  if (argc !=5) 
    {
      cerr << "Not correct number of arguments! Should be "
	   << argv[0] << " <number of iterations> <number of lines printed> <interval> <battery voltage>"
	   << endl;
      return 1; //int exception
    }

  //if declared in try/catch, it will not exist for the rest of the program. must be declared
  //(and instantiated???) in this scope.
  int no_of_iterations{};
  int no_of_prints{};
  double interval{};
  double battery_voltage{};

  //try/catch cases for every conversion from string->int/double.
  //if okay, it will move on to the next case.
  //if it recieves invalid_argument, the string passed from command line
  //can't be parsed into an int (like "hejsan" -> int is not allowed)
  //if it recieves out_of_range, the string represents a number too large for
  //the computer to handle (stoi() for unsigned integers exist?)
   
   
  try
    {
      no_of_iterations = stoi(argv[1]);
    }
  catch (invalid_argument e) //check if even parsable
    {
      cerr << "CL argument passed to <number of iterations> \"" << argv[1]
	   << "\" is not parsable to an integer!" << endl;
      return 1;
    }
  catch (out_of_range e)    //if parsable, check if too large (or too small)
    //(try passing +/- 23452345234523452345234523452345234 as no_of_iterations in command line)
    {
      cerr << "CL argument passed to <number of iterations> \"" << argv[1] << "\" is too large!" << endl;
      return 1;
    }
     

  try
    {
      no_of_prints = stoi(argv[2]);
    }
  catch(invalid_argument e)
    {
      cerr << "CL argument passed to <number of iterations> \"" << argv[2] << "\" is not parsable to an integer!" << endl;
      return 1;
    }
  catch (out_of_range e)
    {
      cerr << "CL argument passed to <number of iterations> \"" << argv[2] << "\" is too large!" << endl;
      return 1;
    }
   
  try
    {
      interval = stod(argv[3]);
    }
  catch (invalid_argument e)
    {
      cerr << "CL argument passed to <interval> \"" << argv[3] << "\" is not parsable to a double!" << endl;
      return 1;
    }
  catch (out_of_range e)
    {
      cerr << "CL argument passed to <number of iterations> \"" << argv[3] << "\" is too large!" << endl;
      return 1;
    }
   
  try
    {
      battery_voltage = stod(argv[4]);
    }
  catch (invalid_argument e)
    {
      cerr << "CL argument passed to <battery voltage> \"" << argv[4] << "\" is not parsable to a double!" << endl;
      return 1;
    }
  catch (out_of_range e)
    {
      cerr << "CL argument passed to <number of iterations> \"" << argv[4] << "\" is too large!" << endl;
      return 1;
    }
   
  
  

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
