#ifndef RESISTOR_H //If not defined define
#define RESISTOR_H

#include "component.h"
#include "connection.h"


class Resistor : public Component
{
  
public:
  
  Resistor(std::string const& res_name, double res_ohm,
	   Connection& in_connect, Connection& out_connect);

  double get_current() const override;
  void simulate(double interval) override;

private:
  
  double resistance; //ohm
  
};

#endif
