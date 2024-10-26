#include <iostream>

using namespace std;

void fun_put(int const fun)
{
  cout << fun << endl;
  
  if (fun == 0)
    {
      return;
    }
  //framåtrekursion
  fun_put(fun - 1);
  //bakåtrekursion
  cout << fun << endl;
  return;
}

int main()
{

  fun_put(15);

}
