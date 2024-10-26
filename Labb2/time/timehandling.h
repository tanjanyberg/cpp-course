#ifndef TIMEHANDLING_H
#define TIMEHANDLING_H
#include <string>
#include <ostream>
#include <istream>

//TODO: complementary work needed, your program does not compile with
//      "g++ -std=c++17 timehandling.cc time_test.cc".

//Student answer: ignored by demand, use pre-compiled object file

//TODO: complementary work needed, structs do not need constructors but more
//      importantly should never have them defined in the header file.

//Student answer: solved, added makeTime() in test_file for easier syntax
//in testing

//TODO: Complementary work needed, you have not implemented all 6 comparison
//      operators. (you are missing <= and >=)



struct Time
{
  int hours{};
  int minutes{};
  int seconds{};
};


//operators
bool operator<(Time const& leftTime, Time const& rightTime);
bool operator>(Time const& leftTime, Time const& rightTime);
bool operator==(Time const& leftTime, Time const& rightTime);
bool operator!=(Time const& leftTime, Time const& rightTime);
//The two missing operators <= and >=.
bool operator<=(Time const& leftTime, Time const& rightTime);
bool operator>=(Time const& leftTime, Time const& rightTime);


Time operator+(Time const& time, int secondToAdd );
Time operator-(Time const& time, int secondToAdd );
Time& operator++(Time& time);
Time operator++(Time& time, int);
Time& operator--(Time& time);
Time operator--(Time& time, int);


std::ostream& operator<<(std::ostream& outstream, Time const& time);
std::istream& operator>>(std::istream& inputstream, Time& time);


//functions
bool is_am(Time const& time);
bool is_valid(Time const& time);
std::string to_string(Time const& time,
		      bool const am_pm_format);

#endif //TIMEHANDLING_H
