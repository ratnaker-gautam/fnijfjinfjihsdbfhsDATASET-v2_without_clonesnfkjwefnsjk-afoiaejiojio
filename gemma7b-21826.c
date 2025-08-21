//Gemma-7B DATASET v1.0 Category: Dice Roller ; Style: visionary
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int roll_number = 0;
    int result = 0;
    char symbol = 'A';

    // Create a psychedelic dice roller interface
    printf("Welcome to the Astral Dice Roller!\n");
    printf("-----------------------\n");
    printf("Press 'r' to roll the dice.\n");
    printf("Press 'q' to quit.\n");

    // Loop until the user quits
    while (symbol != 'q')
    {
        // Get the user input
        char input = getchar();

        // Check if the user wants to roll the dice
        if (input == 'r')
        {
            // Roll the dice
            roll_number = rand() % 6 + 1;

            // Update the result
            result = roll_number;

            // Display the result
            printf("You rolled a %d.\n", result);

            // Draw a psychedelic symbol
            switch (roll_number)
            {
                case 1:
                    symbol = 'A';
                    break;
                case 2:
                    symbol = 'B';
                    break;
                case 3:
                    symbol = 'C';
                    break;
                case 4:
                    symbol = 'D';
                    break;
                case 5:
                    symbol = 'E';
                    break;
                case 6:
                    symbol = 'F';
                    break;
            }

            // Print the symbol
            printf("%c\n", symbol);
        }
    }

    // Farewell message
    printf("Thank you for playing the Astral Dice Roller!\n");

    return 0;
}