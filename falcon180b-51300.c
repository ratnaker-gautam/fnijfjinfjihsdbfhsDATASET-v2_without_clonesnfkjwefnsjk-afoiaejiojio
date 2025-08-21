//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int main() {
    FILE *fp;
    char line[1000];
    char *token;
    Word words[MAX_WORDS];
    int num_words = 0;
    int i;

    srand(time(NULL));

    fp = fopen("spam.txt", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, " \t\r\n\f\v");
        while (token!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Max number of words reached.\n");
                exit(1);
            }
            strcpy(words[num_words].word, token);
            words[num_words].count = 0;
            num_words++;
            token = strtok(NULL, " \t\r\n\f\v");
        }
    }

    for (i = 0; i < num_words; i++) {
        words[i].count = rand() % 10 + 1;
    }

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}