#include "resistor.h"

Resistor::Resistor(std::string const& res_name, double res_ohm,
		   Connection& in_connect, Connection& out_connect) :
  Component{res_name, in_connect, out_connect}, resistance{res_ohm}
{
}

double Resistor::get_current() const 
{
  return get_voltage()/resistance;
}

void Resistor::simulate(double interval)
{
  double diff{get_current()*interval};
  if (in.voltage < out.voltage)
    {
      out.voltage -= diff;
      in.voltage  += diff;
    }
  else
    {
      out.voltage += diff;
      in.voltage  -= diff;
    }
}
