//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20
#define MAX_ERRORS 10
#define WPM_RANGE 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} Word;

void initializeWords(Word words[]) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        words[i].length = rand() % MAX_WORD_LENGTH + 1;
        words[i].word[0] = tolower(rand() % 26 + 'a');
        int j;
        for (j = 1; j < words[i].length; j++) {
            words[i].word[j] = tolower(rand() % 26 + 'a');
        }
        words[i].word[words[i].length] = '\0';
    }
}

int main() {
    srand(time(NULL));
    Word words[MAX_WORDS];
    initializeWords(words);
    int numErrors = 0;
    int wpm = 0;
    int startTime = clock();
    char input[MAX_WORD_LENGTH];
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        printf("Type the following word: %s\n", words[i].word);
        fgets(input, MAX_WORD_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';
        if (strcmp(input, words[i].word)!= 0) {
            numErrors++;
        }
        if (i == MAX_WORDS - 1) {
            break;
        }
    }
    int endTime = clock();
    double elapsedTime = (double)(endTime - startTime) / CLOCKS_PER_SEC;
    wpm = (int)((MAX_WORDS - numErrors) * WPM_RANGE / elapsedTime);
    printf("You typed %d words correctly.\n", MAX_WORDS - numErrors);
    printf("You typed %d words per minute.\n", wpm);
    return 0;
}