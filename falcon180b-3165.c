//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int length;
    int found;
} Word;

void initWords(Word *words) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        words[i].found = 0;
    }
}

void generateRandomWord(char *word) {
    int length = rand() % MAX_WORD_LEN + 1;
    int i;
    for (i = 0; i < length; i++) {
        word[i] = rand() % 26 + 'a';
    }
    word[length] = '\0';
}

void printWords(Word *words) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].found) {
            printf("%-20s - found\n", words[i].word);
        } else {
            printf("%-20s - not found\n", words[i].word);
        }
    }
}

int main() {
    srand(time(NULL));

    Word words[MAX_WORDS];
    initWords(words);

    int numWords;
    printf("Enter the number of words to generate: ");
    scanf("%d", &numWords);

    int i;
    for (i = 0; i < numWords; i++) {
        char word[MAX_WORD_LEN];
        generateRandomWord(word);
        printf("Enter word #%d: ", i + 1);
        scanf(" %s", word);
        strcpy(words[i].word, word);
    }

    int numGuesses;
    printf("Enter the number of guesses for each word: ");
    scanf("%d", &numGuesses);

    for (i = 0; i < numWords; i++) {
        int j;
        for (j = 0; j < numGuesses; j++) {
            char guess[MAX_WORD_LEN];
            printf("Guess #%d for word #%d: ", j + 1, i + 1);
            scanf(" %s", guess);
            if (strcmp(guess, words[i].word) == 0) {
                words[i].found = 1;
            }
        }
        printf("\n");
    }

    printWords(words);

    return 0;
}