#ifndef CIRCUIT_H //If not defined define
#define CIRCUIT_H

#include "component.h"
#include <vector>

class Circuit
{

 public:
  Circuit();
  ~Circuit();

  void simulate(int iterations, int print_diff, double interval);
  void add(Component* const comp_to_push);

 private:
  std::vector<Component*> circuit;
  void print_header() const;
};

#endif
