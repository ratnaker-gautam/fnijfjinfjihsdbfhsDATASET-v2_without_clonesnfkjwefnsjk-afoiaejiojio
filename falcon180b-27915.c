//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORDS 100
#define WORD_LENGTH 10

int main() {
    char words[MAX_WORDS][WORD_LENGTH];
    int numWords = 0;
    int score = 0;
    int correctWords = 0;
    int incorrectWords = 0;
    int totalWords = 0;

    srand(time(NULL));

    for (int i = 0; i < MAX_WORDS; i++) {
        words[i][0] = (char) (rand() % 26 + 'a');
        for (int j = 1; j < WORD_LENGTH; j++) {
            words[i][j] = (char) (rand() % 26 + 'a');
        }
    }

    printf("Welcome to the Typing Speed Test!\n");
    printf("You will be typing %d words.\n", MAX_WORDS);

    for (int i = 0; i < MAX_WORDS; i++) {
        printf("Word %d: %s\n", i + 1, words[i]);
        totalWords++;
    }

    for (int i = 0; i < MAX_WORDS; i++) {
        printf("Type word %d: ", i + 1);
        char input[WORD_LENGTH + 1];
        scanf("%s", input);
        input[WORD_LENGTH] = '\0';

        if (strcmp(input, words[i]) == 0) {
            correctWords++;
        } else {
            incorrectWords++;
        }

        totalWords++;
    }

    score = (int) ((double) correctWords / totalWords * 100);

    printf("\nYou typed %d correct words and %d incorrect words.\n", correctWords, incorrectWords);
    printf("Your score is %d%%\n", score);

    return 0;
}