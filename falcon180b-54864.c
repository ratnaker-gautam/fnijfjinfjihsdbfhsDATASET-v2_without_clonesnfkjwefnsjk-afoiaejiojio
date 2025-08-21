//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WORD_LENGTH 5
#define NUM_WORDS 20
#define MAX_ATTEMPTS 3
#define DELAY 100000

char words[NUM_WORDS][WORD_LENGTH] = {
    "hello",
    "world",
    "programming",
    "is",
    "fun",
    "I",
    "love",
    "coding",
    "in",
    "C",
    "and",
    "other",
    "languages",
    "too",
    "but",
    "C",
    "is",
    "my",
    "favorite",
    "language"
};

int main() {
    int i, j, attempts, correct = 0, incorrect = 0;
    char input[WORD_LENGTH];
    for (i = 0; i < NUM_WORDS; i++) {
        printf("Word %d: ", i + 1);
        for (j = 0; j < WORD_LENGTH; j++) {
            printf("*");
        }
        printf("\n");
    }
    srand(time(NULL));
    for (i = 0; i < NUM_WORDS; i++) {
        int wordIndex = rand() % NUM_WORDS;
        strcpy(input, words[wordIndex]);
        attempts = 0;
        while (attempts < MAX_ATTEMPTS) {
            printf("Word %d: ", i + 1);
            for (j = 0; j < WORD_LENGTH; j++) {
                if (input[j] == '*') {
                    printf("*");
                } else {
                    printf("%c", input[j]);
                }
            }
            printf("\n");
            fflush(stdout);
            scanf("%s", input);
            if (strcmp(input, words[wordIndex]) == 0) {
                correct++;
                break;
            } else {
                incorrect++;
                attempts++;
            }
        }
        if (attempts == MAX_ATTEMPTS) {
            printf("Incorrect!\n");
        }
    }
    printf("You got %d correct and %d incorrect.\n", correct, incorrect);
    return 0;
}