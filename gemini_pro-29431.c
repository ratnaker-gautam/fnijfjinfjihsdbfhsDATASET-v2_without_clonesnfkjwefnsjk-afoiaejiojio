//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

// The paranoid programmer's motto:
// "If you are not paranoid, then you are not paying attention."

// A paranoid programmer never trusts the user.
// Never trust user input!

// Paranoid programming techniques:
// 1. Validate all user input.
// 2. Use strong data types.
// 3. Check for errors after every function call.
// 4. Use defensive coding techniques.
// 5. Be suspicious of everything.

// A paranoid programmer's greedy algorithm:
// 1. Start with the smallest problem you can solve.
// 2. Solve the problem using the simplest method you can.
// 3. Check for errors after every step.
// 4. Repeat steps 1-3 until the problem is solved.

// A paranoid programmer's example greedy algorithm:
// The problem: Find the minimum number of coins needed to make change for a given amount of money.

// The solution:
// 1. Start with the smallest coin denomination.
// 2. Add the coin to the change until the amount of change is greater than or equal to the amount of money.
// 3. Repeat steps 1-2 until the amount of change is equal to the amount of money.

// The code:

int main(int argc, char *argv[])
{
    // Validate user input.
    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s <amount of money>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Convert the user input to a strong data type.
    double amount_of_money = atof(argv[1]);

    // Check for errors.
    if (amount_of_money <= 0)
    {
        fprintf(stderr, "Error: The amount of money must be positive.\n");
        return EXIT_FAILURE;
    }

    // Use a strong data type for the number of coins.
    int number_of_coins = 0;

    // Use defensive coding techniques.
    while (amount_of_money > 0)
    {
        // Add the smallest coin denomination to the change.
        if (amount_of_money >= 1.00)
        {
            amount_of_money -= 1.00;
            number_of_coins++;
        }
        else if (amount_of_money >= 0.25)
        {
            amount_of_money -= 0.25;
            number_of_coins++;
        }
        else if (amount_of_money >= 0.10)
        {
            amount_of_money -= 0.10;
            number_of_coins++;
        }
        else if (amount_of_money >= 0.05)
        {
            amount_of_money -= 0.05;
            number_of_coins++;
        }
        else if (amount_of_money >= 0.01)
        {
            amount_of_money -= 0.01;
            number_of_coins++;
        }
        else
        {
            fprintf(stderr, "Error: The amount of money is not valid.\n");
            return EXIT_FAILURE;
        }

        // Check for errors.
        if (amount_of_money < 0)
        {
            fprintf(stderr, "Error: The amount of money is negative.\n");
            return EXIT_FAILURE;
        }
    }

    // Print the result.
    printf("The minimum number of coins needed to make change for %f is %d.\n", amount_of_money, number_of_coins);

    return EXIT_SUCCESS;
}