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

bool print_shots = true;


// Function prototypes 
bool at_least_two_alive(bool A_alive, bool B_alive, bool C_alive);

// Four shooting functions
void Aaron_shoots1(bool& B_alive, bool& C_alive);
void Bob_shoots(bool& A_alive, bool& C_alive);
void Charlie_shoots(bool& A_alive, bool& B_alive);
void Aaron_shoots2(bool& B_alive, bool& C_alive);

// Simulation function prototype
int simulate_duel(int strategy);

// Unit test function prototypes
void test_at_least_two_alive(void);

//Unit tests for the four shooting 
void test_Aaron_shoots1(void);
void test_Bob_shoots(void);
void test_Charlie_shoots(void);
void test_Aaron_shoots2(void);

int main()
{
    srand(time(0));

    cout << "*** Welcome to Xiao Qin's Duel Simulator ***\n\n";
    
    
    test_at_least_two_alive();
    test_Aaron_shoots1();
    test_Bob_shoots();
    test_Charlie_shoots();
    test_Aaron_shoots2();

    print_shots = false;

    // Strategy 1
    cout << "\nReady to test strategy 1 (run 10000 times):\n";

    int A_wins1 = 0;
    int B_wins1 = 0;
    int C_wins1 = 0;

    for (int i = 0; i < DUEL_COUNT; i++)
    {
        int winner = simulate_duel(1);

        if (winner == 1)
            A_wins1++;
        else if (winner == 2)
            B_wins1++;
        else
            C_wins1++;
    }

    cout << "Aaron won " << A_wins1 << "/" << DUEL_COUNT
         << " duels or " << (double)A_wins1 / DUEL_COUNT * 100 << "%\n";

    cout << "Bob won " << B_wins1 << "/" << DUEL_COUNT
         << " duels or " << (double)B_wins1 / DUEL_COUNT * 100 << "%\n";

    cout << "Charlie won " << C_wins1 << "/" << DUEL_COUNT
         << " duels or " << (double)C_wins1 / DUEL_COUNT * 100 << "%\n";

    // Strategy 2
    cout << "\nReady to test strategy 2 (run 10000 times):\n";

    int A_wins2 = 0;
    int B_wins2 = 0;
    int C_wins2 = 0;

    for (int i = 0; i < DUEL_COUNT; i++)
    {
        int winner = simulate_duel(2);

        if (winner == 1)
            A_wins2++;
        else if (winner == 2)
            B_wins2++;
        else
            C_wins2++;
    }

    cout << "Aaron won " << A_wins2 << "/" << DUEL_COUNT
         << " duels or " << (double)A_wins2 / DUEL_COUNT * 100 << "%\n";

    cout << "Bob won " << B_wins2 << "/" << DUEL_COUNT
         << " duels or " << (double)B_wins2 / DUEL_COUNT * 100 << "%\n";

    cout << "Charlie won " << C_wins2 << "/" << DUEL_COUNT
         << " duels or " << (double)C_wins2 / DUEL_COUNT * 100 << "%\n";

    if (A_wins2 > A_wins1)
        cout << "\nStrategy 2 is better than strategy 1.\n";
    else
        cout << "\nStrategy 1 is better than strategy 2.\n";

    return 0;
}

// Checks if at least two people are alive
bool at_least_two_alive(bool A_alive, bool B_alive, bool C_alive)
{
    return (A_alive + B_alive + C_alive) >= 2;
}

// Aaron shoots at the most accurate living opponent
void Aaron_shoots1(bool& B_alive, bool& C_alive)
{
    if (C_alive)
    {
         if (print_shots)
        {
            cout << "Aaron is shooting at Charlie\n";
        }

        if (rand() % AARON_HIT_ODDS == 0)
        {
            C_alive = false;
            if (print_shots)
            {
                cout << "Charlie is dead.\n";
            }
        }
        else
            if (print_shots)
            {
                cout << "Aaron misses.\n";
            }
    }
    else if (B_alive)
    {

        if (print_shots)
        {
            cout << "Aaron is shooting at Bob\n";
        }

        if (rand() % AARON_HIT_ODDS == 0)
        {
            B_alive = false;
            if (print_shots)
            {
                cout << "Bob is dead.\n";
            }
        }
        else
            if (print_shots)
            {
                cout << "Aaron misses.\n";
            }
    }
}
// Bob shoots at the most accurate living opponent
void Bob_shoots(bool& A_alive, bool& C_alive)
{
    if (C_alive)
    {
         if (print_shots)
        {
            cout << "Bob is shooting at Charlie\n";
        }

        if (rand() % BOB_HIT_ODDS == 0)
        {
            C_alive = false;

            if (print_shots) 
            {
                cout << "Charlie is dead.\n";
            }
        }
        else
            if (print_shots)
            {
                cout << "Bob misses.\n";
            }

    }
    else if (A_alive)
    {
         if (print_shots)
        {
            cout << "Bob is shooting at Aaron\n";
        }

        if (rand() % BOB_HIT_ODDS == 0)
        {
            A_alive = false;
            if (print_shots)
            {
                cout << "Aaron is dead.\n";
            }
        }
        else
            if (print_shots)
            {
                cout << "Bob misses.\n";
            }
    }
}


// 
// Charlie always hits his target
void Charlie_shoots(bool& A_alive, bool& B_alive)
{
    if (B_alive)
    {
         if (print_shots)
        {
            cout << "Charlie is shooting at Bob\n";
        }
        B_alive = false;
        if (print_shots)
        {
            cout << "Bob is dead.\n";
        }
    }
    else if (A_alive)
    {
         if (print_shots)
        {
            cout << "Charlie is shooting at Aaron\n";
        }
        A_alive = false;
        if (print_shots)
        {
            cout << "Aaron is dead.\n";
        }
    }
}

// Aaron intentionally misses his first shot
void Aaron_shoots2(bool& B_alive, bool& C_alive)
{
    if (B_alive && C_alive)
    {
         if (print_shots)
        {
            cout << "Aaron intentionally misses his first shot\n";
            cout << "Both Bob and Charlie are alive.\n";
        }
    }
    else
        Aaron_shoots1(B_alive, C_alive);
}

// duel simulation goes here
int simulate_duel(int strategy)
{
    bool A_alive = true;
    bool B_alive = true;
    bool C_alive = true;

    bool first_shot = true;

    while (at_least_two_alive(A_alive, B_alive, C_alive))
    {
        // Aaron's turn
        if (A_alive)
        {
            if (strategy == 2 && first_shot)
                Aaron_shoots2(B_alive, C_alive);
            else
                Aaron_shoots1(B_alive, C_alive);

            first_shot = false;
        }

        // Bob's turn
        if (at_least_two_alive(A_alive, B_alive, C_alive) && B_alive)
            Bob_shoots(A_alive, C_alive);

        // Charlie's turn
        if (at_least_two_alive(A_alive, B_alive, C_alive) && C_alive)
            Charlie_shoots(A_alive, B_alive);
    }

    if (A_alive)
        return 1;
    else if (B_alive)
        return 2;
    else
        return 3;
}

// Unit test at_least_two_alive
void test_at_least_two_alive(void)
{
    cout << "Unit Testing 1: Function at_least_two_alive()\n";

    cout << "Case 1: Aaron alive, Bob alive, Charlie alive\n";
    assert(at_least_two_alive(true, true, true) == true);
    cout << "Case passed ...\n";

    cout << "Case 2: Aaron alive, Bob alive, Charlie dead\n";
    assert(at_least_two_alive(true, true, false) == true);
    cout << "Case passed ...\n";

    cout << "Case 3: Aaron dead, Bob dead, Charlie alive\n";
    assert(at_least_two_alive(false, false, true) == false);
    cout << "Case passed ...\n";

    cout << "Case 4: Aaron alive, Bob dead, Charlie dead\n";
    assert(at_least_two_alive(true, false, false) == false);
    cout << "Case passed ...\n";
}
// Unit test Aaron1 (do this for others)
void test_Aaron_shoots1(void)
{
    cout << "\nUnit Testing 2: Function Aaron_shoots1()\n";

    bool B_alive, C_alive;

    cout << "Case 1: Bob alive, Charlie alive\n";
    B_alive = true;
    C_alive = true;
    Aaron_shoots1(B_alive, C_alive);
    assert(B_alive);
    cout << "Case passed ...\n";

    cout << "Case 2: Bob dead, Charlie alive\n";
    B_alive = false;
    C_alive = true;
    Aaron_shoots1(B_alive, C_alive);
    assert(!B_alive);
    cout << "Case passed ...\n";

    cout << "Case 3: Bob alive, Charlie dead\n";
    B_alive = true;
    C_alive = false;
    Aaron_shoots1(B_alive, C_alive);
    assert(!C_alive);
    cout << "Case passed ...\n";
}
// Unit test Bob
void test_Bob_shoots(void)
{
    cout << "\nUnit Testing 3: Function Bob_shoots()\n";

    bool A_alive;
    bool C_alive;

    cout << "Case 1: Aaron alive, Charlie alive\n";
    A_alive = true;
    C_alive = true;

    Bob_shoots(A_alive, C_alive);

    // Bob targets Charlie, so Aaron must remain alive.
    assert(A_alive);
    cout << "Case passed ...\n";

    cout << "Case 2: Aaron alive, Charlie dead\n";
    A_alive = true;
    C_alive = false;

    Bob_shoots(A_alive, C_alive);

    // Charlie cannot become alive again.
    assert(!C_alive);
    cout << "Case passed ...\n";

    cout << "Case 3: Aaron dead, Charlie alive\n";
    A_alive = false;
    C_alive = true;

    Bob_shoots(A_alive, C_alive);

    // Aaron must remain dead.
    assert(!A_alive);
    cout << "Case passed ...\n";
}

// Unit test Charlie
void test_Charlie_shoots(void)
{
    cout << "\nUnit Testing 4: Function Charlie_shoots()\n";

    bool A_alive, B_alive;

    cout << "Case 1: Aaron alive, Bob alive\n";
    A_alive = true;
    B_alive = true;
    Charlie_shoots(A_alive, B_alive);
    assert(A_alive && !B_alive);
    cout << "Case passed ...\n";

    cout << "Case 2: Aaron dead, Bob alive\n";
    A_alive = false;
    B_alive = true;
    Charlie_shoots(A_alive, B_alive);
    assert(!A_alive && !B_alive);
    cout << "Case passed ...\n";

    cout << "Case 3: Aaron alive, Bob dead\n";
    A_alive = true;
    B_alive = false;
    Charlie_shoots(A_alive, B_alive);
    assert(!A_alive);
    cout << "Case passed ...\n";
}

// Unit test Aaron2
void test_Aaron_shoots2(void)
{
    cout << "\nUnit Testing 5: Function Aaron_shoots2()\n";

    bool B_alive, C_alive;

    cout << "Case 1: Bob alive, Charlie alive\n";
    B_alive = true;
    C_alive = true;
    Aaron_shoots2(B_alive, C_alive);
    assert(B_alive && C_alive);
    cout << "Case passed ...\n";

    cout << "Case 2: Bob dead, Charlie alive\n";
    B_alive = false;
    C_alive = true;
    Aaron_shoots2(B_alive, C_alive);
    assert(!B_alive);
    cout << "Case passed ...\n";

    cout << "Case 3: Bob alive, Charlie dead\n";
    B_alive = true;
    C_alive = false;
    Aaron_shoots2(B_alive, C_alive);
    assert(!C_alive);
    cout << "Case passed ...\n";
}

