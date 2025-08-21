//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordFrequency;

void readWords(FILE *fp, WordFrequency words[]) {
    char line[100];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int len = strlen(word);
            if (len > MAX_WORD_LEN) {
                len = MAX_WORD_LEN;
            }
            strncpy(words[hash(word) % MAX_WORDS].word, word, len);
            words[hash(word) % MAX_WORDS].count++;
            word = strtok(NULL, ",.?!;:");
        }
    }
}

int hash(char *word) {
    int hash = 0;
    while (*word) {
        hash = (hash * 31) ^ tolower(*word++);
    }
    return hash;
}

void printWords(WordFrequency words[]) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    WordFrequency words[MAX_WORDS];
    readWords(fp, words);

    printWords(words);

    fclose(fp);
    return 0;
}