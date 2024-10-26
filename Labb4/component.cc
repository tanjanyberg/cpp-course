#include "component.h"
#include "math.h"

Component::Component(std::string component_name,
		     Connection& inconnect, Connection& outconnect)
  : name{component_name}, in{inconnect}, out{outconnect}
{
}

double Component::get_voltage() const
{
  return fabs(out.voltage - in.voltage); //fabs
}

std::string Component::get_name() const
{
  return name;
}



