//MISTRAL-7B DATASET v1.0 Category: Typing Speed Test ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WORD_LENGTH 12
#define NUM_WORDS 1

void print_instructions() {
    printf("\nWelcome to the Peaceful C Typing Speed Test!\n\n");
    printf("Type the following phrase as many times as you wish:\n");
    printf("'the wind in the willows'\n\n");
    printf("Your words per minute (wpm) will be displayed after each attempt.\n");
}

void print_attempt_result(int wpm) {
    printf("\nYour wpm for this attempt: %d\n", wpm);
}

void print_attempt_info(int attempts, int wpm) {
    printf("\nAttempt %d: ", attempts + 1);
    print_attempt_result(wpm);
}

void type_word(char *word) {
    clock_t start, end;
    double elapsed_time;

    start = clock();
    fgets(word, WORD_LENGTH + 1, stdin);

    // Remove newline character from fgets input
    if (word[WORD_LENGTH] == '\n') {
        word[WORD_LENGTH] = '\0';
    }

    end = clock();
    elapsed_time = (double)(end - start) / CLOCKS_PER_SEC;
    int wpm = (int)(WORD_LENGTH / elapsed_time * 60);

    printf("Typing '%s' took %.2f seconds, which equates to %d wpm.\n", word, elapsed_time, wpm);
}

int main() {
    char the_wind_in_the_willows[NUM_WORDS][WORD_LENGTH + 1] = {
        "the wind in the willows",
        "the wind in the willows",
        // Add more copies of the word here if needed
    };

    int attempts = 0;
    while (1) {
        print_instructions();

        for (int i = 0; i < NUM_WORDS; i++) {
            char word[WORD_LENGTH + 1];
            strcpy(word, the_wind_in_the_willows[i]);
            type_word(word);
        }

        char choice;
        printf("Do you want to try again? (y/n): ");
        scanf("%c", &choice);
        if (choice == 'n') {
            break;
        }

        attempts++;
    }

    printf("\nThank you for using the Peaceful C Typing Speed Test!\n");
    return 0;
}