//Falcon2-11B DATASET v1.0 Category: Terminal Based Game ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    // Seed the random number generator
    srand(time(NULL));

    // Set the number to be guessed
    int number = (rand() % 101) + 1;

    // Set the maximum number of attempts
    int attempts = 10;

    // Print the message to the terminal
    printf("Guess a number between 1 and 100.\n");

    int guess;
    int is_correct = 0;
    int guess_number = 0;
    int guesses_left = 0;

    // Loop until the player either wins or loses
    while(guesses_left > 0)
    {
        printf("Guess: ");
        scanf("%d", &guess);

        if (guess == number)
        {
            printf("You win!\n");
            is_correct = 1;
            break;
        }
        else
        {
            guesses_left -= 1;
            guess_number = guess;

            if (guess > number)
            {
                printf("Too high!\n");
            }
            else
            {
                printf("Too low!\n");
            }
        }
    }

    if(guesses_left == 0)
    {
        printf("You lose!\n");
    }

    return 0;
}