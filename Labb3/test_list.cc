// This test program uses a test framework supporting TDD and BDD.
// You are not required to use the framework, but encouraged to.
// Code:
// https://github.com/philsquared/Catch.git
// Documentation:
// https://github.com/philsquared/Catch/blob/master/docs/tutorial.md

// You ARE however required to implement all test cases outlined here,
// even if you do it by way of your own function for each case.  You
// are recommended to solve the cases in order, and rerun all tests
// after you modify your code.

// This define lets Catch create the main test program
// (Must be in only one place!)
#define CATCH_CONFIG_MAIN
#include "catch.hpp"
#include "list.h"
#include <random>
#include <iostream>

//=======================================================================
// Test cases
//=======================================================================

TEST_CASE( "Create an empty list" ) {
  List l{};

  REQUIRE( l.is_empty() );
  REQUIRE( l.size() == 0 );
  
}


TEST_CASE( "Insert elements" )
{
  List test_list{};
  test_list.insert(5);

  REQUIRE_FALSE( test_list.is_empty() );
  REQUIRE( test_list.size() == 1 );

  test_list.insert(7);

  REQUIRE_FALSE( test_list.is_empty() );
  REQUIRE( test_list.size() == 2 );
  
  test_list.insert(6);

  REQUIRE_FALSE( test_list.is_empty() );
  REQUIRE( test_list.size() == 3 );
  
}

TEST_CASE( "Test At" )
{
  List test_list{};
  test_list.insert(5);
  test_list.insert(7);  
  test_list.insert(9);
  test_list.insert(11);
  test_list.insert(13);  
  test_list.insert(15);

  REQUIRE( test_list.at(0) == 5  );
  REQUIRE( test_list.at(1) == 7  );
  REQUIRE( test_list.at(2) == 9  );
  REQUIRE( test_list.at(3) == 11 );
  REQUIRE( test_list.at(4) == 13 );
  REQUIRE( test_list.at(5) == 15 );

  REQUIRE( test_list.size() == 6 );


}

TEST_CASE( "Remove elements by value" )
{
  List test_list{};
  test_list.insert(5);
  test_list.insert(7);  
  test_list.insert(9);
  test_list.insert(11);
  test_list.insert(13);  
  test_list.insert(15);
  REQUIRE( test_list.size() == 6 );
    
  test_list.remove(9);
  REQUIRE( test_list.size() == 5 );
  REQUIRE_FALSE( test_list.at(2) == 9 );

  test_list.remove(9);
  REQUIRE( test_list.size() == 5 );
  REQUIRE_FALSE( test_list.at(2) == 9 );


  test_list.remove(15);
  REQUIRE( test_list.size() == 4 );
  REQUIRE_FALSE( test_list.at(4) == 15 );
  
  test_list.remove(15);
  REQUIRE( test_list.size() == 4 );
  REQUIRE_FALSE( test_list.at(4) == 15 );
  
  REQUIRE( test_list.at(0) == 5  );
  REQUIRE( test_list.at(1) == 7  );
  REQUIRE( test_list.at(2) == 11 );
  REQUIRE( test_list.at(3) == 13 );

  
  test_list.remove(5);
  REQUIRE( test_list.size() == 3 );
  REQUIRE_FALSE( test_list.at(0) == 5 );
  
  test_list.remove(7);
  test_list.remove(11);
  test_list.remove(13);

  REQUIRE( test_list.size() == 0 );
  REQUIRE( test_list.is_empty() );
  
  
}

TEST_CASE( "Remove all" )
{
  List test_list{};
  test_list.insert(5);
  test_list.insert(7);  
  test_list.insert(9);
  test_list.insert(11);
  test_list.insert(13);  
  test_list.insert(15);
  REQUIRE( test_list.size() == 6 );


  test_list.remove_all();
  REQUIRE( test_list.size() == 0 );
  

}

TEST_CASE( "Copy constructor" ) //Deep copy
{
  List my_list{};
  my_list.insert(5);
  my_list.insert(7);  
  my_list.insert(9);
  my_list.insert(11);
  my_list.insert(13);  
  my_list.insert(15);

  List tmp_list{my_list};
  REQUIRE( my_list.size() == tmp_list.size() );
  for ( int counter{0} ; counter < tmp_list.size() ; ++counter )

    {
      CHECK( my_list.at(counter) == tmp_list.at(counter));
      
    }
  
  my_list.remove(7);
  REQUIRE( my_list.size() == 5 ); 
  REQUIRE( tmp_list.size() == 6 );

  CHECK( my_list.at(1) == 9 );
  CHECK( tmp_list.at(1) == 7 );

  my_list.remove_all();

  REQUIRE( my_list.size() == 0 );
  REQUIRE( tmp_list.size() == 6 );
  
}

void test_copy_assign_op(List const& test_list) //test_list unmodifiable -> copy
{
  List tmp_list{};      //default constructor
  tmp_list.insert(8);   //existing data in list
  tmp_list = test_list; //copy_assign, no modification of test_list

  tmp_list.remove(7);

  REQUIRE( tmp_list.at(1) != test_list.at(1)); //Valgrind says no leaks
    
}

TEST_CASE( "Copy-assignment operator" ) //Deep copy
{
    
  List my_list{};
  my_list.insert(5);
  my_list.insert(7);  
  my_list.insert(9);
  my_list.insert(11);
  my_list.insert(13);  
  my_list.insert(15);

  test_copy_assign_op(my_list);

}


List test_move_assign_op() 
{
  List tmp_list{};
  tmp_list.insert(5);
  tmp_list.insert(7);
  tmp_list.insert(9);
  tmp_list.insert(11);
  tmp_list.insert(13);
  tmp_list.insert(15);

  return tmp_list;
}

TEST_CASE( "Move-assignment operator" )
{

  List test_list{};

  test_list.insert(72);
  REQUIRE( test_list.at(0) == 72 );
  CHECK( test_list.size() == 1 );
  
  test_list = test_move_assign_op(); //no need to force move operator
  REQUIRE( test_list.size() == 6 );
  
  CHECK( test_list.at(0) == 5  );
  CHECK( test_list.at(1) == 7  );
  CHECK( test_list.at(2) == 9  );
  CHECK( test_list.at(3) == 11 );
  CHECK( test_list.at(4) == 13 );
  CHECK( test_list.at(5) == 15 );
}

  
TEST_CASE( "Move constructor" )

{

  List my_list{std::move(test_move_assign_op())}; //force move constructor, wouldn't do it otherwise:(


  REQUIRE( my_list.size() == 6);
  
  CHECK( my_list.at(0) == 5  );
  CHECK( my_list.at(1) == 7  );
  CHECK( my_list.at(2) == 9  );
  CHECK( my_list.at(3) == 11 );
  CHECK( my_list.at(4) == 13 );
  CHECK( my_list.at(5) == 15 );
  
}

TEST_CASE( "Test print function" )
{
  std::cout << "\n=== Print test! ===" << std::endl;
  std::cout << "Print recently constructed list:" << std::endl;
  List my_list{};
  my_list.print();
 
    
  std::cout << "\nInsert odd values 5-15 out of order and print:" << std::endl;
  my_list.insert(15);
  my_list.insert(7);  
  my_list.insert(9);
  my_list.insert(13);
  my_list.insert(11);  
  my_list.insert(5);
  
  my_list.print();

  std::cout << "\nRemove all elements and print:" << std::endl;
  my_list.remove_all();
  my_list.print();

  std::cout << "=== End print test! ===" << std::endl;
}



//  <- No leaks above this point ->
// <- Only leeks below this point ->
//           _.-._ _
//        __:-.\|.'/_
//       \  \ \ |  .'/
//        \  \ \'.' /
//         \  `./  /
//          \     /
//          |    .|
//          |:..::|
//          |:::::|    
//          |:::::|
//          |:::::|
//          ):::::(
//          `.:::.'
//            """
 
