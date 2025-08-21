//LLAMA2-13B DATASET v1.0 Category: Game ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 1024
#define MAGIC_NUMBER 42

void print_rainbow(void) {
    for (int i = 0; i < 7; i++) {
        printf("\033[38;5;%d;%d;%dmp", i * 30, 0, 0);
        sleep(1);
    }
}

int main() {
    srand(time(NULL));
    char password[MAX_LENGTH];
    int guesses = 0;
    int correct = 0;

    printf("Welcome to the Cryptic Cave! Enter your password: ");
    fgets(password, MAX_LENGTH, stdin);

    while (strcmp(password, "cryptic") != 0) {
        guesses++;
        printf("Incorrect password. Guess again: ");
        fgets(password, MAX_LENGTH, stdin);

        if (guesses >= 7) {
            printf("You have exceeded the maximum number of guesses. Game over!");
            break;
        }

        if (strcmp(password, "cryptic") == 0) {
            correct++;
            printf("Correct password! You have won the game!\n");
            break;
        }
    }

    if (correct == 0) {
        printf("You have not guessed the correct password. Game over!");
    } else {
        printf("You have guessed the correct password %d times out of %d attempts.", correct, guesses);
    }

    print_rainbow();

    return 0;
}