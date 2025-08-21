//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: automated
#include <stdio.h>
#include <stdlib.h>

void play_game()
{
    system("clear");
    int num_guesses = 0;
    int target_num = rand() % 100 + 1;
    char guess_char;

    printf("I'm thinking of a number between 1 and 100.\n");
    printf("Guess the number: ");

    while (num_guesses < 5)
    {
        guess_char = getchar();
        guess_char = toupper(guess_char);

        if (guess_char == 'A')
        {
            if (target_num > 50)
            {
                printf("Too high!\n");
            }
            else
            {
                printf("You're close!\n");
            }
        }
        else if (guess_char == 'B')
        {
            if (target_num < 50)
            {
                printf("Too low!\n");
            }
            else
            {
                printf("You're close!\n");
            }
        }
        else if (guess_char == 'C')
        {
            if (target_num == 50)
            {
                printf("You guessed the number!\n");
            }
            else
            {
                printf("Incorrect guess.\n");
            }
        }
        else
        {
            printf("Invalid input.\n");
        }

        num_guesses++;
    }

    if (num_guesses == 5)
    {
        printf("Sorry, you ran out of guesses.\n");
    }
}

int main()
{
    play_game();

    return 0;
}