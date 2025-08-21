//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NUMBER 100000
#define MAGIC_NUMBER 42

int main() {
    int number, guess, attempts = 0;
    char guess_string[10];

    srand(time(NULL));

    printf("Welcome to the Safe Arithmetic Game! \n");
    printf("I will think of a number between 1 and %d, and you have to guess it using basic arithmetic operations (+, -, x, /).\n", MAX_NUMBER);

    do {
        printf("Please enter your guess: ");
        fgets(guess_string, 10, stdin);
        guess = atoi(guess_string);

        if (guess == 42) {
            printf("Congratulations! You guessed the Magic Number %d! \n", MAGIC_NUMBER);
            break;
        }

        if (guess < 0 || guess > MAX_NUMBER) {
            printf("Invalid guess. Please enter a number between 1 and %d. \n", MAX_NUMBER);
            attempts++;
            continue;
        }

        int result = 0;
        switch (guess) {
            case 1:
                result = (rand() % MAX_NUMBER) + 1;
                break;
            case 2:
                result = (rand() % MAX_NUMBER) - 1;
                break;
            case 3:
                result = (rand() % MAX_NUMBER) * 2;
                break;
            case 4:
                result = (rand() % MAX_NUMBER) / 2;
                break;
            default:
                printf("Invalid operation. Please enter a valid operation (1, 2, 3, or 4). \n");
                attempts++;
                continue;
        }

        printf("I think of the number %d, you guessed %d. The result is %d. \n", result, guess, result * guess);

        if (result * guess == MAGIC_NUMBER) {
            printf("You won! The Magic Number is %d. \n", MAGIC_NUMBER);
            break;
        }

    } while (attempts < 5);

    if (attempts == 5) {
        printf("Sorry, you ran out of attempts. The Magic Number was %d. \n", MAGIC_NUMBER);
    }

    return 0;
}