//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 15
#define MAX_USER_INPUT_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} Word;

void initWords(Word words[]) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        strcpy(words[i].word, "");
        words[i].length = 0;
    }
}

void addWord(Word words[], char word[]) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].length == 0) {
            strcpy(words[i].word, word);
            words[i].length = strlen(word);
            break;
        }
    }
}

void removeLastChar(char str[]) {
    int i;
    for (i = strlen(str) - 1; i >= 0; i--) {
        str[i] = '\0';
    }
}

int main() {
    Word words[MAX_WORDS];
    initWords(words);

    char userInput[MAX_USER_INPUT_LENGTH];
    int correctWords = 0, incorrectWords = 0, totalWords = 0;

    srand(time(NULL));
    int randomIndex;

    while (1) {
        printf("Enter a word: ");
        fgets(userInput, MAX_USER_INPUT_LENGTH, stdin);
        userInput[strcspn(userInput, "\n")] = '\0';

        int wordLength = strlen(userInput);
        if (wordLength > MAX_WORD_LENGTH) {
            printf("Word is too long. Please enter a shorter word.\n");
            continue;
        }

        int i;
        for (i = 0; i < wordLength; i++) {
            if (!isalpha(userInput[i])) {
                printf("Word contains non-alphabetic characters. Please enter a valid word.\n");
                break;
            }
        }

        if (i == wordLength) {
            int found = 0;
            for (i = 0; i < MAX_WORDS; i++) {
                if (strcmp(userInput, words[i].word) == 0) {
                    found = 1;
                    break;
                }
            }

            if (!found) {
                addWord(words, userInput);
            }
        }

        totalWords++;

        if (totalWords == 10) {
            printf("Your typing speed is %d words per minute.\n", totalWords / ((double)10 / 60));
            break;
        }
    }

    return 0;
}