#ifndef BATTERY_H //If not defined define
#define BATTERY_H

#include "component.h"
#include "connection.h"


class Battery : public Component
{
  
 public:
  
  Battery(std::string const& bat_name, double voltage,
	  Connection& in_connect, Connection& out_connect);

  double get_current() const override;
  void simulate(double interval) override;

 private:
  
  double voltage; //volt
  
};

#endif
