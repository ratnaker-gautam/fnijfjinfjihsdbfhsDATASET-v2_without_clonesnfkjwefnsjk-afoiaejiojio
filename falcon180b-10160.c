//Falcon-180B DATASET v1.0 Category: Game ; Style: surrealist
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <ctype.h>

#define MAX_WORDS 50
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int score;
} Word;

void initWords(Word words[]) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        words[i].word[0] = '\0';
        words[i].score = 0;
    }
}

void generateWords(Word words[], int numWords) {
    int i;
    for (i = 0; i < numWords; i++) {
        int wordLen = rand() % (MAX_WORD_LEN + 1);
        char word[MAX_WORD_LEN];
        int j;
        for (j = 0; j < wordLen; j++) {
            word[j] = rand() % 26 + 'a';
        }
        word[j] = '\0';
        strcpy(words[i].word, word);
        words[i].score = rand() % 100;
    }
}

void displayWords(Word words[], int numWords) {
    int i;
    for (i = 0; i < numWords; i++) {
        printf("%s - %d points\n", words[i].word, words[i].score);
    }
}

int main() {
    srand(time(NULL));
    Word words[MAX_WORDS];
    initWords(words);
    int numWords = rand() % (MAX_WORDS + 1);
    generateWords(words, numWords);
    displayWords(words, numWords);
    return 0;
}