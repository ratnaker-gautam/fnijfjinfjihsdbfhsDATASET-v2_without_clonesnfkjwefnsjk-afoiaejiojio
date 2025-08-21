//Gemma-7B DATASET v1.0 Category: Dice Roller ; Style: immersive
#include <stdio.h>
#include <stdlib.h>

int main()
{
    // Initialize variables
    int roll_number = 0;
    int result = 0;
    char symbol = ' ';

    // Create a loop to simulate rolling the dice
    for (roll_number = 1; roll_number <= 3; roll_number++)
    {
        // Generate a random number between 1 and 6
        result = rand() % 6 + 1;

        // Print the result of the roll
        printf("You rolled a %d!", result);

        // Assign a symbol to the result based on its value
        switch (result)
        {
            case 1:
                symbol = 'D';
                break;
            case 2:
                symbol = 'R';
                break;
            case 3:
                symbol = 'T';
                break;
            case 4:
                symbol = 'F';
                break;
            case 5:
                symbol = 'H';
                break;
            case 6:
                symbol = 'C';
                break;
        }

        // Print the symbol
        printf("The symbol is: %c\n", symbol);
    }

    // Print a goodbye message
    printf("Thanks for playing! See you next time!");

    return 0;
}