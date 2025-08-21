//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 10
#define NUM_LETTERS 26

char words[MAX_WORDS][WORD_LENGTH+1];
int numWords = 0;

void init() {
    for (int i = 0; i < MAX_WORDS; i++) {
        words[i][0] = '\0';
    }
    numWords = 0;
}

void addWord(char* word) {
    if (numWords >= MAX_WORDS) {
        printf("Error: Too many words.\n");
        return;
    }
    strcpy(words[numWords], word);
    numWords++;
}

void printWords() {
    for (int i = 0; i < numWords; i++) {
        printf("%s ", words[i]);
    }
    printf("\n");
}

int main() {
    init();
    char input[100];
    while (fgets(input, 100, stdin)!= NULL) {
        int len = strlen(input);
        if (len == 1) {
            addWord(input);
        }
        else if (len > WORD_LENGTH) {
            printf("Error: Word is too long.\n");
        }
        else {
            input[len] = '\0';
            addWord(input);
        }
    }
    printWords();
    return 0;
}