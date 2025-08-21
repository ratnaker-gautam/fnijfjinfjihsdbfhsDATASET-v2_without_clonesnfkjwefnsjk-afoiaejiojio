//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int freq;
} WordFreq;

void initWords(WordFreq* words) {
    memset(words, 0, sizeof(WordFreq) * MAX_WORDS);
}

void addWord(WordFreq* words, char* word) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].freq++;
            return;
        }
    }
    if (i < MAX_WORDS) {
        strcpy(words[i].word, word);
        words[i].freq = 1;
    }
}

void printWords(WordFreq* words) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].freq > 0) {
            printf("%s: %d\n", words[i].word, words[i].freq);
        }
    }
}

int main() {
    FILE* fp;
    char line[1024];
    char word[MAX_WORD_LEN];
    WordFreq words[MAX_WORDS];

    initWords(words);

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        char* p = strtok(line, ",.?!;:");
        while (p!= NULL) {
            if (strlen(p) > 0) {
                addWord(words, p);
            }
            p = strtok(NULL, ",.?!;:");
        }
    }

    fclose(fp);

    printWords(words);

    return 0;
}