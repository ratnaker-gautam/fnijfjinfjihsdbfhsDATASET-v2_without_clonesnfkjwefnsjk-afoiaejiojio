//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
    int correct;
    int incorrect;
    float accuracy;
} Word;

typedef struct {
    Word words[MAX_WORDS];
    int numWords;
    int totalWords;
    int correctWords;
    int incorrectWords;
    float accuracy;
} Test;

void initTest(Test* test) {
    test->numWords = 0;
    test->totalWords = 0;
    test->correctWords = 0;
    test->incorrectWords = 0;
    test->accuracy = 0;
}

void addWord(Test* test, char* word) {
    Word* newWord = &test->words[test->numWords];
    strcpy(newWord->word, word);
    newWord->length = strlen(word);
    newWord->correct = 0;
    newWord->incorrect = 0;
    newWord->accuracy = 0;
    test->numWords++;
    test->totalWords++;
}

void startTest(Test* test) {
    int i;
    time_t startTime, endTime;
    time(&startTime);
    for (i = 0; i < test->numWords; i++) {
        Word* word = &test->words[i];
        printf("Type \"%s\": ", word->word);
        fflush(stdout);
        char input[MAX_WORD_LENGTH];
        fgets(input, MAX_WORD_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';
        int inputLength = strlen(input);
        if (inputLength == word->length && strcasecmp(input, word->word) == 0) {
            word->correct++;
        } else {
            word->incorrect++;
        }
        test->totalWords++;
    }
    time(&endTime);
    test->accuracy = (float)test->correctWords / test->totalWords * 100;
    printf("Accuracy: %.2f%%\n", test->accuracy);
    printf("WPM: %.2f\n", (test->totalWords - test->incorrectWords) / (endTime - startTime) * 60);
}

int main() {
    Test test;
    initTest(&test);
    addWord(&test, "The quick brown fox jumps over the lazy dog");
    addWord(&test, "Pack my box with five dozen liquor jugs");
    addWord(&test, "How vexingly quick daft zebras jump");
    addWord(&test, "Sphinx of black quartz, judge my vow");
    addWord(&test, "The five boxing wizards jump quickly");
    startTest(&test);
    return 0;
}