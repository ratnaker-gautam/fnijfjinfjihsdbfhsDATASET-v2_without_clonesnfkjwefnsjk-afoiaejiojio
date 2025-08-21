//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORD_LENGTH 50
#define MAX_WORD_COUNT 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} Word;

Word words[MAX_WORD_COUNT];

int main() {
    int numWords, wordIndex, correctWords = 0, incorrectWords = 0, totalWords = 0;
    char input[MAX_WORD_LENGTH];
    int inputLength;

    srand(time(NULL));
    numWords = rand() % MAX_WORD_COUNT + 1;

    for (wordIndex = 0; wordIndex < numWords; wordIndex++) {
        words[wordIndex].length = rand() % MAX_WORD_LENGTH + 1;
        strncpy(words[wordIndex].word, "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ", words[wordIndex].length);
        words[wordIndex].word[words[wordIndex].length] = '\0';
    }

    printf("Welcome to the Typing Speed Test!\n");
    printf("You will be typing %d words.\n", numWords);

    for (wordIndex = 0; wordIndex < numWords; wordIndex++) {
        printf("Word %d: ", wordIndex + 1);
        fflush(stdout);
        fgets(input, MAX_WORD_LENGTH, stdin);
        inputLength = strlen(input);

        if (inputLength == words[wordIndex].length && strcmp(input, words[wordIndex].word) == 0) {
            correctWords++;
        } else {
            incorrectWords++;
        }

        totalWords++;
    }

    printf("\nTest complete!\n");
    printf("You typed %d words correctly and %d words incorrectly.\n", correctWords, incorrectWords);
    printf("Your typing speed is %d words per minute.\n", totalWords / (5 * numWords));

    return 0;
}