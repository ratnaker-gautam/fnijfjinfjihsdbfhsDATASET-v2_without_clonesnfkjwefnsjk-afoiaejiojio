//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 1000
#define MIN_WPM 10

struct Word {
    char word[MAX_WORD_LENGTH];
    int length;
};

struct Test {
    int numWords;
    struct Word words[MAX_NUM_WORDS];
};

int main(int argc, char *argv[]) {
    srand(time(NULL));
    int numTests = 5;
    struct Test tests[numTests];

    // Generate random words for each test
    for (int i = 0; i < numTests; i++) {
        int numWords = rand() % MAX_NUM_WORDS + 1;
        tests[i].numWords = numWords;
        for (int j = 0; j < numWords; j++) {
            int wordLength = rand() % MAX_WORD_LENGTH + 1;
            char word[wordLength];
            for (int k = 0; k < wordLength; k++) {
                word[k] = rand() % 26 + 'a';
            }
            word[wordLength - 1] = '\0';
            strcpy(tests[i].words[j].word, word);
            tests[i].words[j].length = strlen(word);
        }
    }

    // Run each test
    for (int i = 0; i < numTests; i++) {
        int totalWords = 0;
        int correctWords = 0;
        int wpm = 0;
        printf("Test %d:\n", i + 1);
        for (int j = 0; j < tests[i].numWords; j++) {
            printf("Word %d: %s\n", j + 1, tests[i].words[j].word);
            char input[MAX_WORD_LENGTH];
            fgets(input, MAX_WORD_LENGTH, stdin);
            input[strcspn(input, "\n")] = '\0';
            if (strcmp(input, tests[i].words[j].word) == 0) {
                correctWords++;
            }
            totalWords++;
        }
        wpm = (int)(((double)correctWords / totalWords) * (60 / 5.0) * tests[i].numWords);
        if (wpm < MIN_WPM) {
            printf("Your typing speed is too slow. Please try again.\n");
        } else {
            printf("Your typing speed is %d words per minute.\n", wpm);
        }
    }

    return 0;
}