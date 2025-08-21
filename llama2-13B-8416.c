//LLAMA2-13B DATASET v1.0 Category: Game ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 20
#define MAX_GUESSES 10

// Structure to store a name and its corresponding guesses
typedef struct {
    char name[MAX_NAME_LENGTH];
    int guesses[MAX_GUESSES];
} name_guess_t;

// Function to generate a random name
void generate_name(name_guess_t *ng) {
    int i;
    for (i = 0; i < MAX_NAME_LENGTH; i++) {
        ng->name[i] = 'a' + (rand() % 26);
    }
}

// Function to generate a random guess
void generate_guess(name_guess_t *ng) {
    int i;
    for (i = 0; i < MAX_GUESSES; i++) {
        ng->guesses[i] = (rand() % 10) + 1;
    }
}

// Function to check if a guess is correct
int is_correct(name_guess_t *ng, int guess) {
    int i;
    for (i = 0; i < MAX_NAME_LENGTH; i++) {
        if (ng->name[i] == guess) {
            return 1;
        }
    }
    return 0;
}

// Function to display the result of a guess
void display_result(name_guess_t *ng, int guess) {
    int i;
    for (i = 0; i < MAX_NAME_LENGTH; i++) {
        printf("%c", ng->name[i]);
    }
    printf(" %d", guess);
    printf("\n");
}

int main() {
    name_guess_t ng;

    // Generate a random name
    generate_name(&ng);

    // Generate a random guess
    generate_guess(&ng);

    // Loop until the guess is correct or all guesses are used up
    int correct = 0;
    while (!correct && ng.guesses[0] > 0) {
        // Make a guess
        int guess = ng.guesses[0];

        // Check if the guess is correct
        if (is_correct(&ng, guess)) {
            // Display the result of the guess
            display_result(&ng, guess);
            correct = 1;
        }

        // Decrease the number of guesses left
        ng.guesses[0]--;
    }

    // If all guesses are used up, display the result
    if (ng.guesses[0] == 0) {
        display_result(&ng, -1);
    }

    return 0;
}