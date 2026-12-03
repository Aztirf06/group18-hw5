#include <iostream>
#include <stdlib.h>
#include <assert.h>
#include <ctime>

using namespace std;

//constants 
const int DUEL_COUNT = 10000;
const int AARON_HIT_ODDS = 3;
const int BOB_HIT_ODDS = 2;
const int CHARLIE_HIT_ODDS = 1;

// Function prototypes 
bool at_least_two_alive(bool A_alive, bool B_alive, bool C_alive);

// Four shooting functions
void Arron_shoots1(bool& B_alive, bool& C_alive);
void Bob_shoots(bool& A_alive, bool& C_alive);
void Charlie_shoots(bool& A_alive, bool& B_alive);
void Aaron_shoots2(bool& B_alive, bool& C_alive);

// Unit test function prototypes
void test_at_least_two_alive(void);

//Unit tests for the four shooting 
void test_Aaron_shoots1(void);
void test_Bob_shoots(void);
void test_Charlie_shoots(void);
void test_Aaron_shoots2(void);

int main()
{
    
}
