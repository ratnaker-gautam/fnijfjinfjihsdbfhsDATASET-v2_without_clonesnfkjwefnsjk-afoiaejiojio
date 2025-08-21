//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WORD_COUNT 10
#define WORD_LENGTH 5
#define MAX_ATTEMPTS 3
#define DELAY 1000000 // 1 second delay

char words[WORD_COUNT][WORD_LENGTH + 1] = {
    "apple", "banana", "cherry", "date", "elderberry",
    "fig", "grape", "honeydew", "kiwi", "lemon"
};

int main() {
    int i, j, attempts, correct = 0, wrong = 0;
    char input[WORD_LENGTH + 1];

    srand(time(NULL));
    for (i = 0; i < WORD_COUNT; i++) {
        int index = rand() % WORD_COUNT;
        strcpy(words[i], words[index]);
    }

    printf("Welcome to the Typing Speed Test!\n");
    printf("You will have %d attempts to type each word correctly.\n", MAX_ATTEMPTS);

    for (i = 0; i < WORD_COUNT; i++) {
        printf("\nWord %d: ", i + 1);
        for (j = 0; j < WORD_LENGTH; j++) {
            printf("_");
        }
        printf("\n");

        attempts = 0;
        while (attempts < MAX_ATTEMPTS) {
            printf("Attempt %d: ", attempts + 1);
            scanf("%s", input);

            if (strcmp(input, words[i]) == 0) {
                correct++;
                break;
            } else {
                wrong++;
                printf("Incorrect.\n");
            }

            attempts++;
            usleep(DELAY);
        }

        if (attempts == MAX_ATTEMPTS) {
            printf("Time's up! The correct answer was: %s\n", words[i]);
        }
    }

    printf("\nResults:\n");
    printf("Correct: %d\n", correct);
    printf("Incorrect: %d\n", wrong);

    return 0;
}