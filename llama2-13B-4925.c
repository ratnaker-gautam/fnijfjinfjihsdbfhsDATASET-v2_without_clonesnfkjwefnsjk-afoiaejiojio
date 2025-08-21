//LLAMA2-13B DATASET v1.0 Category: Game ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100
#define DEEP_BREATHS 5

void deepBreaths(void);

int main() {
    setbuf(stdin, NULL);
    setbuf(stdout, NULL);

    printf("Welcome to my calm and soothing program...\n");

    // Take a few deep breaths...
    deepBreaths();

    printf("Now, let's focus on the present moment...\n");

    // Generate a random word and display it on the screen.
    char word[MAX_LENGTH];
    srand(time(NULL));
    strcpy(word, " ");
    for (int i = 0; i < MAX_LENGTH; i++) {
        word[i] = 'a' + (rand() % 26);
    }
    printf("The word of the day is: %s\n", word);

    // Ask the user to guess the word.
    char guess[MAX_LENGTH];
    printf("Can you guess the word? ");
    fgets(guess, MAX_LENGTH, stdin);

    // Check if the guess is correct.
    int correct = strcmp(word, guess);
    if (correct == 0) {
        printf("Congratulations! You guessed the word correctly! \n");
    } else {
        printf("No worries, try again! \n");
    }

    // Take a few more deep breaths...
    deepBreaths();

    return 0;
}

void deepBreaths(void) {
    for (int i = 0; i < DEEP_BREATHS; i++) {
        printf("Inhale... ");
        sleep(1);
        printf("Exhale... ");
        sleep(1);
    }
}