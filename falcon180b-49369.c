//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define WORD_LEN 50

// structure to store word and its frequency
struct WordFreq {
    char word[WORD_LEN];
    int freq;
};

// function to compare two words
int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

// function to count words in a file
int countWords(FILE *fp, struct WordFreq *words) {
    char word[WORD_LEN];
    char *line = NULL;
    size_t len = 0;
    ssize_t read;
    int count = 0;

    while ((read = getline(&line, &len, fp))!= -1) {
        char *token = strtok(line, " ");
        while (token!= NULL) {
            strcpy(word, token);
            struct WordFreq *w = bsearch(word, words, MAX_WORDS, sizeof(struct WordFreq), compareWords);
            if (w == NULL) {
                w = (struct WordFreq *)malloc(sizeof(struct WordFreq));
                strcpy(w->word, word);
                w->freq = 1;
                qsort(words, count, sizeof(struct WordFreq), compareWords);
                words[count++] = *w;
            } else {
                w->freq++;
            }
            token = strtok(NULL, " ");
        }
    }

    return count;
}

// function to print word frequency in descending order
void printFreq(struct WordFreq *words, int count) {
    qsort(words, count, sizeof(struct WordFreq), compareWords);
    for (int i = 0; i < count; i++) {
        printf("%s %d\n", words[i].word, words[i].freq);
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    struct WordFreq *words = (struct WordFreq *)malloc(MAX_WORDS * sizeof(struct WordFreq));
    int count = countWords(fp, words);

    printf("Word frequency:\n");
    printFreq(words, count);

    free(words);
    fclose(fp);

    return 0;
}