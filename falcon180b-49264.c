//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAX_WORDS 100
#define WORD_LENGTH_MIN 5
#define WORD_LENGTH_MAX 15
#define TARGET_WPM 60
#define TARGET_ACCURACY 90

typedef struct {
    char word[MAX_WORDS][WORD_LENGTH_MAX];
    int length;
    int accuracy;
} TypingTest;

void generateWords(TypingTest* test) {
    srand(time(NULL));
    for (int i = 0; i < test->length; i++) {
        int wordLength = rand() % (WORD_LENGTH_MAX - WORD_LENGTH_MIN + 1) + WORD_LENGTH_MIN;
        for (int j = 0; j < wordLength; j++) {
            test->word[i][j] = 'a' + rand() % 26;
        }
        test->word[i][wordLength] = '\0';
    }
}

void startTest(TypingTest* test) {
    printf("Test started...\n");
    printf("Words to type:\n");
    for (int i = 0; i < test->length; i++) {
        printf("%s\n", test->word[i]);
    }
    printf("Press enter to begin...\n");
    getchar();
    clock_t startTime = clock();
    int correctWords = 0;
    while (true) {
        char input[WORD_LENGTH_MAX];
        fgets(input, WORD_LENGTH_MAX, stdin);
        input[strcspn(input, "\n")] = '\0';
        if (strcmp(input, test->word[correctWords]) == 0) {
            correctWords++;
        } else {
            printf("Incorrect word!\n");
        }
        if (correctWords == test->length) {
            clock_t endTime = clock();
            double elapsedTime = ((double) (endTime - startTime)) / CLOCKS_PER_SEC;
            int wpm = (int) (test->length / (elapsedTime * 60));
            int accuracy = (int) ((double) correctWords / test->length * 100);
            printf("Test finished!\n");
            printf("Words per minute: %d\n", wpm);
            printf("Accuracy: %d%%\n", accuracy);
            return;
        }
    }
}

int main() {
    TypingTest test;
    test.length = MAX_WORDS;
    generateWords(&test);
    startTest(&test);
    return 0;
}