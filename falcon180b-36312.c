//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>

#define MAX_LENGTH 100
#define NUM_WORDS 10

typedef struct {
    char word[MAX_LENGTH];
    int length;
} Word;

void generateWords(Word words[]) {
    int i;
    for (i = 0; i < NUM_WORDS; i++) {
        char word[MAX_LENGTH];
        int length = rand() % 10 + 5;
        int j;
        for (j = 0; j < length; j++) {
            char c = rand() % 26 + 'a';
            word[j] = toupper(c);
        }
        strcpy(words[i].word, word);
        words[i].length = length;
    }
}

void displayWords(Word words[]) {
    int i;
    for (i = 0; i < NUM_WORDS; i++) {
        printf("%s (%d)\n", words[i].word, words[i].length);
    }
}

int main() {
    srand(time(NULL));
    Word words[NUM_WORDS];
    generateWords(words);
    displayWords(words);
    int numGuesses = 0;
    int correctGuesses = 0;
    char guess[MAX_LENGTH];
    while (1) {
        printf("Enter your guess: ");
        scanf("%s", guess);
        numGuesses++;
        int i;
        for (i = 0; i < NUM_WORDS; i++) {
            if (strcmp(guess, words[i].word) == 0) {
                correctGuesses++;
                printf("You guessed '%s' correctly!\n", guess);
                break;
            }
        }
        if (i == NUM_WORDS) {
            printf("Incorrect guess.\n");
        }
    }
    printf("You made %d guesses, %d of which were correct.\n", numGuesses, correctGuesses);
    return 0;
}