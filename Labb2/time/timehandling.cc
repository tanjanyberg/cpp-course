#include "timehandling.h"
#include <sstream>
#include <iomanip>
using namespace std;


bool operator<(Time const& leftTime, Time const& rightTime)
{

  if (leftTime.hours < rightTime.hours)
    {
      return true;
    }
  else if (leftTime.hours == rightTime.hours &&
	   leftTime.minutes < rightTime.minutes)
    {
      return true;
    }
  else if (leftTime.hours == rightTime.hours &&
       leftTime.minutes == rightTime.minutes &&
	leftTime.seconds < rightTime.seconds)
    {
      return true;
    }

  return false;

}

//turn that frown upside-down-HAXZ:
bool operator>(Time const& leftTime, Time const& rightTime)
{
  return rightTime < leftTime;
}

bool operator==(Time const& leftTime, Time const& rightTime)
{

  return leftTime.hours == rightTime.hours   &&
       leftTime.minutes == rightTime.minutes &&
       leftTime.seconds == rightTime.seconds;

}

bool operator!=(Time const& leftTime, Time const& rightTime)
{
  return !(leftTime == rightTime);
}

//Here are the two missing comparison operators <= and >=.
bool operator<=(Time const& leftTime, Time const& rightTime)
{
  return !(leftTime>rightTime);
}

bool operator>=(Time const& leftTime, Time const& rightTime)
{
  return !(leftTime<rightTime);
}

Time operator+(Time const& time, int const secondToAdd )
{
  int diff{secondToAdd};
  int hour{diff/3600};
  diff -= hour*3600;
  hour += time.hours;

  int minute{diff/60};
  diff -= minute*60;
  minute += time.minutes;

  int second{diff + time.seconds};

  minute += second/60;
  second %=60;
  hour += minute/60;
  minute %= 60;
  hour %= 24;

 Time timeToReturn {hour, minute, second};
 return timeToReturn;

}

Time operator-(Time const& time, int const secondToAdd )
{
  Time negativeTime{time + (-1*secondToAdd)};
  int hour {negativeTime.hours};
  int minute{negativeTime.minutes};
  int second{negativeTime.seconds};

  if (second <0) {
    second +=60;
    minute-=1;
  }

  if (minute<0) {
    minute+=60;
    hour-=1;
  }
 if (hour<0) {
    hour+=24;
  }

 Time timeToReturn {hour, minute, second};
 return timeToReturn;

}


Time& operator++(Time& time)//++a
{
  time = time + 1;
  return time;
}

Time operator++(Time& time, int) //a++
{
  Time tempTime{time};
  ++time;
  return tempTime;
}

Time& operator--(Time& time)//--a
{
  time = time -1;
  return time;
}

Time operator--(Time& time, int) //a--
{
  Time tempTime{time};
  --time;
  return tempTime;
}


std::ostream& operator<<(std::ostream& outstream, Time const& time)
{
  outstream << to_string(time, false);
  return outstream;
}


std::istream& operator>>(std::istream& inputstream, Time& time)
{
//COMMENT: This function is very well written as far as I can tell without
//         running it!
  int bufferHour{};
  int bufferMinute{};
  int bufferSecond{};


  inputstream >> bufferHour; //get input hours
  inputstream.ignore(); //skip :
  inputstream >> bufferMinute; //get input minutes
  inputstream.ignore(); //skip :
  inputstream >> bufferSecond; //get input seconds

  //COMMENT: This line is too long :(
  Time timeToTest {bufferHour, bufferMinute, bufferSecond};
  if (is_valid(timeToTest)
      && !inputstream.fail())
    {
      time.hours = bufferHour;
      time.minutes = bufferMinute;
      time.seconds = bufferSecond;
    }
  else {
    inputstream.setstate(ios_base::failbit);
  }


  return inputstream;

  }



bool is_valid(Time const& time)
{
  return time.hours < 24 && time.hours >= 0 &&
    time.minutes < 60 && time.minutes >= 0 &&
    time.seconds < 60 && time.seconds >= 0;
}

bool is_am(Time const& time)
{
  return time.hours < 12;
}


std::string to_string(Time const& time, bool const am_pm_format)
{
  if (!is_valid(time))
    {
      return "";
    }

  if (am_pm_format)
    {
      stringstream ss{};

      if (time.hours%12 == 0)
	{
	  ss << "12:";
	}
      else {
	ss << setfill('0') << setw(2) << time.hours%12 << ':';
      }

      ss <<  setfill('0') << setw(2) << time.minutes << ':'
	 <<  setfill('0') << setw(2) << time.seconds;

      if (time.hours < 12)
	{
	  ss << " am";
	}
      else
	{
	  ss << " pm";
	}

      return ss.str();

    }

  stringstream ss;
  ss << setfill('0') << setw(2) << time.hours   << ':'
     << setfill('0') << setw(2) << time.minutes << ':'
     <<  setfill('0') << setw(2) << time.seconds;

  return ss.str();


}
