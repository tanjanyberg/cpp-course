#include "timehandling.h"
#include "catch.hpp"
#include <sstream>

Time makeTime(int hour, int minute, int second)
{
  Time timeToRet {hour, minute, second};
  return timeToRet;
}

// operator tests:
TEST_CASE("testing <-operator")
{
  CHECK_FALSE(makeTime(12,00,00) < makeTime(12,00,00));

  CHECK(makeTime(12,00,00) < makeTime(12,00,01));
  CHECK(makeTime(00,00,00) < makeTime(23, 59, 59));
}

TEST_CASE("testing >-operator")
{
  CHECK_FALSE(makeTime(12,00,00) > makeTime(12,00,00));

  CHECK(makeTime(12,00,01) > makeTime(12,00,00));
  CHECK(makeTime(23,59,59) > makeTime(00, 00, 00));
}

//<= test case
TEST_CASE("testing <=-operator")
{
  CHECK(makeTime(12,00,00) <= makeTime(12,00,00));
  CHECK(makeTime(00,00,00) <= makeTime(23,59,59));
  
  CHECK_FALSE(makeTime(12,00,01) <= makeTime(12,00,00));
}

//>= test case
TEST_CASE("testing >=-operator")
{
  CHECK(makeTime(12,00,00) >= makeTime(12,00,00));
  CHECK(makeTime(00,00,00) >= makeTime(00,00,00));

  CHECK_FALSE(makeTime(00,00,00) >= makeTime(23,59,59));
}

TEST_CASE("testing ==-operator")
{
  
    //COMMENT: Good use of require!!
  REQUIRE(makeTime(12,00,00) == makeTime(12,00,00));
  REQUIRE(makeTime(00,00,00) == makeTime(00,00,00));

  REQUIRE_FALSE(makeTime(12,00,00) == makeTime(00,00,00));
}

TEST_CASE("testing !=-operator")
{
  REQUIRE_FALSE(makeTime(12,00,00) != makeTime(12,00,00));
  REQUIRE_FALSE(makeTime(00,00,00) != makeTime(00,00,00));

  REQUIRE(makeTime(12,00,00) != makeTime(00,00,00));
}

TEST_CASE("testing +-operator")
{
  CHECK(makeTime(12,00,00) + 5    == makeTime(12,00,05));
  CHECK(makeTime(12,00,00) + 3600 == makeTime(13,00,00));
  CHECK(makeTime(23,45,00) + 1800 == makeTime(00,15,00));
  CHECK(makeTime(12,59,59) + 1    == makeTime(13,00,00));
}

TEST_CASE("testing - operator")
{
  CHECK(makeTime(12,00,00) - 5    == makeTime(11,59,55));
  CHECK(makeTime(12,00,00) - 3600 == makeTime(11,00,00));
  CHECK(makeTime(23,45,00) - 1800 == makeTime(23,15,00));
  CHECK(makeTime(00,10,00) - 900  == makeTime(23,55,00));
}

TEST_CASE("testing ++a-operator")
{
  Time test{12,00,00};

  CHECK(++test  == makeTime(12,00,01));
  CHECK_FALSE(test == makeTime(12,00,00));

  test = makeTime(23,59,59);
  CHECK(++test  == makeTime(00,00,00));
  CHECK_FALSE(++test == makeTime(23,59,59));

  test = makeTime(11,59,59);
  // loop min/sec
  for (int min{}; min<60;min++)
    {
      for (int sec{}; sec<60;sec++)
	{
	  CHECK(makeTime(12,min,sec) == ++test);
	}
    }
}


TEST_CASE("testing a++-operator") //kind of also validates ++a - operator
{
  Time test{12,00,00};

  CHECK(test++       == makeTime(12,00,00)); //COMMENT: Good test for postfix!
  CHECK(test         == makeTime(12,00,01));
  CHECK_FALSE(test++ == makeTime(12,00,02));

  test = makeTime(23,59,59);

  CHECK(test++       == makeTime(23,59,59));
  CHECK(test         == makeTime(00,00,00));
  CHECK_FALSE(test++ == makeTime(00,00,01));

  test = makeTime(00,00,00);
  //loop all
  for (int hour{}; hour<24;hour++)
    {
      for (int min{}; min<60;min++)
	{
	  for (int sec{}; sec<60;sec++)
	    {
	      CHECK(makeTime(hour,min,sec) == test++);
	    }
	}
    }
  CHECK(test == makeTime(00,00,00));
}


TEST_CASE("testing --a-operator")
{
  Time test{12,00,00};

  CHECK(--test == makeTime(11,59,59));

  test = makeTime(00,00,00);
  CHECK(--test == makeTime(23,59,59));
  CHECK_FALSE(--test == makeTime(23,59,59));
}


TEST_CASE("testing a-- - operator")
{
  Time test{12,00,00};
  CHECK(test-- == makeTime(12,00,00));
  CHECK(test == makeTime(11,59,59));
}

TEST_CASE("test << operator")
{

  std::stringstream ss{};
  Time test{12,00,00};

  ss << test;

  CHECK(ss.str() == "12:00:00");
  ss.str("");
  ss << ++test;

  CHECK(ss.str() == "12:00:01");
}



TEST_CASE("test >> operator")
{

  Time timeFormat{};
  CHECK(timeFormat == makeTime(00,00,00));
  std::istringstream iss{"12:34:56"};

  iss >> timeFormat;

  CHECK(makeTime(12,34,56) == timeFormat);
  CHECK_FALSE(iss.fail());

  //above checkfalse ensures input is correct (which it should be).
  //stream will however set the eof-flag to true, which is not the
  //responsibility of the operator to handle. therefore, developer should
  //check and clear stream after inputs.
  if (!iss.good())
    {
      iss.clear();
    }


  iss.str("12:22:40");
  CHECK(iss.str() == "12:22:40");
  timeFormat = makeTime(00,00,00);
  CHECK(iss.good());



  iss >> timeFormat;


  CHECK(makeTime(12,22,40) == timeFormat);
  CHECK_FALSE(makeTime(00,00,00) == timeFormat);
  CHECK(to_string(timeFormat, false) == "12:22:40");
  REQUIRE_FALSE(iss.fail());

   if (!iss.good())
    {
      iss.clear();
    }

  iss.str("67:88:90");
  timeFormat = makeTime(00,00,00);
  iss >> timeFormat;

  CHECK(makeTime(00,00,00) == timeFormat);
  CHECK(to_string(timeFormat, false) == "00:00:00");
  REQUIRE(iss.fail());
}


//function tests
TEST_CASE("testing is_valid()")
{
  Time testTime{12,00,00};
  Time badTestTime{24, 61, 61};

  CHECK(is_valid(testTime));
  CHECK_FALSE(is_valid(badTestTime));
}

TEST_CASE("testing is_am()")
{
  Time pmTestTime{12,00,00};
  Time amTestTime{00,00,00};

  CHECK_FALSE(is_am(pmTestTime));
  CHECK(is_am(amTestTime));

}


TEST_CASE("testing to_string()")
{
  Time pmTestTime{12,00,00};
  Time amTestTime{00,00,00};
  Time badTestTime{24, 61, 61};

  CHECK(to_string(pmTestTime, true) == "12:00:00 pm");
  CHECK(to_string(pmTestTime, false) == "12:00:00");

  CHECK(to_string(amTestTime, true) == "12:00:00 am");
  CHECK(to_string(amTestTime, false) == "00:00:00");

  CHECK_FALSE(to_string(pmTestTime, true) == "12:00:00 ");
  CHECK(to_string(badTestTime, true) == "");
  CHECK(to_string(badTestTime, false) == "");
}
