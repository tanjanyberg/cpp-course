#ifndef COMPONENT_H //If not defined define
#define COMPONENT_H


#include <string>
#include "connection.h"



class Component
{
  
public:
  
  Component(std::string component_name,
	    Connection& inconnect, Connection& outconnect);
 
  virtual ~Component() = default;

  //Dessa funktioner implementeras i varje underklass, dvs battery.cc,
  //resistor.cc och capacitor.cc, behöver overrideas i resp headerfil
  virtual double get_current() const = 0;
  virtual void simulate(double interval) = 0;
  
  //Dessa funktioner implementeras i component.cc
  //då de är samma för alla komponenter
  double get_voltage() const;
  std::string get_name() const;


protected: 
  //tillgängliga här och för derived classes
  std::string name;
  Connection& in;
  Connection& out; 
  
};

#endif //COMPONENT_H
  
