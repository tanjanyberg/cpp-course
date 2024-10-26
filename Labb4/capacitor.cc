#include "capacitor.h"
#include "math.h"


Capacitor::Capacitor(std::string const& cap_name, double cap_fahrad,
		     Connection& in_connect, Connection& out_connect) :
  Component{cap_name, in_connect, out_connect},
  capacitance{cap_fahrad}, cap_stored{}
  
{
}

//C(V-L) Sätter L till ett eget attribut hos Capacitor.h (cap_stored) som först har 0 i laddning.

double Capacitor::get_current() const   
{
  return capacitance*(get_voltage()-cap_stored);
}

void Capacitor::simulate(double interval)
{
 
  double moved_charge{capacitance*get_current()*interval};

  if (in.voltage < out.voltage)
    {
      out.voltage -= moved_charge;
      in.voltage  += moved_charge;
      cap_stored  += moved_charge;
    }
  else
    {
      in.voltage  -= moved_charge;
      out.voltage += moved_charge;
      cap_stored += moved_charge;
    }
 
}



