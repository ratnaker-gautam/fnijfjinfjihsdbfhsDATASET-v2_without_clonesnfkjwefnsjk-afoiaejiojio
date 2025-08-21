//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20
#define WPM_THRESHOLD 30

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} Word;

void generateWords(Word words[], int numWords) {
    int i;
    for (i = 0; i < numWords; i++) {
        words[i].length = rand() % MAX_WORD_LENGTH + 1;
        int j;
        for (j = 0; j < words[i].length; j++) {
            words[i].word[j] = 'a' + rand() % 26;
        }
        words[i].word[words[i].length] = '\0';
    }
}

int main() {
    srand(time(NULL));

    int numWords = 10;
    Word words[MAX_WORDS];
    generateWords(words, numWords);

    int correctWords = 0, totalWords = 0;
    double typingSpeed = 0.0;

    char userInput[MAX_WORD_LENGTH];
    int userInputLength;

    printf("Welcome to the Happy Typing Speed Test!\n");
    printf("You will be given %d words to type.\n", numWords);
    printf("Type each word as accurately and quickly as possible.\n");

    int i;
    for (i = 0; i < numWords; i++) {
        printf("Word %d: %s\n", i + 1, words[i].word);
        fflush(stdout);

        fgets(userInput, sizeof(userInput), stdin);
        userInputLength = strlen(userInput);

        if (userInputLength == words[i].length && strcmp(userInput, words[i].word) == 0) {
            correctWords++;
        }

        totalWords++;
    }

    typingSpeed = (double)correctWords / totalWords * 60;

    printf("\n");
    printf("Congratulations! You finished the test!\n");
    printf("Your typing speed is %.2f words per minute.\n", typingSpeed);

    if (typingSpeed >= WPM_THRESHOLD) {
        printf("You are a happy typist!\n");
    } else {
        printf("Keep practicing to become a happy typist!\n");
    }

    return 0;
}