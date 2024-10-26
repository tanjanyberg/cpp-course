#include "battery.h"

Battery::Battery(std::string const& bat_name, double bat_voltage,
		 Connection& in_connect, Connection& out_connect) :
  Component{bat_name, in_connect, out_connect}, voltage{bat_voltage}
{
  in.voltage = voltage;
}

double Battery::get_current() const 
{
  return 0.0;
}

void Battery::simulate(double interval)
{
  out.voltage = voltage;
  in.voltage = 0.0;
}
