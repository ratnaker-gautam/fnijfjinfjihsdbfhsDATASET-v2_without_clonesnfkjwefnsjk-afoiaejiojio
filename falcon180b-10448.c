//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORD_LENGTH 20
#define MAX_WORDS 100
#define MIN_WPM 10
#define MAX_WPM 150

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} Word;

Word words[MAX_WORDS];
int numWords;

void generateWords() {
    srand(time(NULL));
    for (int i = 0; i < MAX_WORDS; i++) {
        char word[MAX_WORD_LENGTH];
        int length = rand() % (MAX_WORD_LENGTH - 3) + 3;
        for (int j = 0; j < length; j++) {
            word[j] = rand() % 26 + 'a';
        }
        word[length] = '\0';
        strcpy(words[i].word, word);
        words[i].length = length;
    }
    numWords = MAX_WORDS;
}

void displayWords() {
    for (int i = 0; i < numWords; i++) {
        printf("%s\n", words[i].word);
    }
}

int main() {
    generateWords();
    int correct = 0;
    int incorrect = 0;
    int total = 0;
    int wpm = MIN_WPM;
    int startTime = clock();
    int endTime = 0;
    char input[MAX_WORD_LENGTH];

    while (total < MAX_WORDS) {
        printf("Enter the word: ");
        fgets(input, MAX_WORD_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';
        if (strcmp(input, words[total].word) == 0) {
            correct++;
        } else {
            incorrect++;
        }
        total++;
        endTime = clock();
        if (endTime - startTime >= CLOCKS_PER_SEC / wpm) {
            break;
        }
    }

    printf("\nCorrect: %d\nIncorrect: %d\nTotal: %d\nWPM: %d\n", correct, incorrect, total, wpm);

    return 0;
}