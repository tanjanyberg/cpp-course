#ifndef CAPACITOR_H
#define CAPACITOR_H

#include "component.h"
#include "connection.h"

class Capacitor : public Component

{
 public:
  
  Capacitor(std::string const& cap_name, double cap_fahrad,
	    Connection& in_connect, Connection& out_connect);

 double get_current() const override;
  // kan ej va const för ändras i C3
  //Blir fel om jag har override, varför??
 void simulate(double interval) override;

  private:

  double capacitance; //fahrad

  //DIDRIK: denna var rätt! :) GÖTT! weho!
  double cap_stored;  //internal voltage

};

#endif
