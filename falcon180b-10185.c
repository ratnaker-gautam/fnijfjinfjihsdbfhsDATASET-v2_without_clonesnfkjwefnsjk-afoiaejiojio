//Falcon-180B DATASET v1.0 Category: Image Classification system ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

typedef struct {
    Word words[MAX_WORDS];
    int numWords;
} Bag;

int compare(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void countWords(Bag *bag, char *text) {
    char *word = strtok(text, ",.?!;:");
    while (word!= NULL) {
        Word *found = bsearch(word, bag->words, bag->numWords, sizeof(Word), compare);
        if (found == NULL) {
            if (bag->numWords >= MAX_WORDS) {
                printf("Error: Maximum number of words reached.\n");
                exit(1);
            }
            strncpy(bag->words[bag->numWords].word, word, MAX_WORD_LENGTH);
            bag->words[bag->numWords].count = 1;
            bag->numWords++;
        } else {
            found->count++;
        }
        word = strtok(NULL, ",.?!;:");
    }
}

void printWords(Bag *bag) {
    qsort(bag->words, bag->numWords, sizeof(Word), compare);
    for (int i = 0; i < bag->numWords; i++) {
        printf("%s: %d\n", bag->words[i].word, bag->words[i].count);
    }
}

int main() {
    srand(time(NULL));
    Bag bag;
    bag.numWords = 0;

    char *text = (char *)malloc(1000000 * sizeof(char));
    FILE *fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }
    fseek(fp, 0, SEEK_END);
    int fileSize = ftell(fp);
    rewind(fp);
    fread(text, sizeof(char), fileSize, fp);
    fclose(fp);

    countWords(&bag, text);
    printWords(&bag);

    return 0;
}