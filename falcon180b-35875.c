//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void readWords(FILE *inputFile, WordFrequency *words) {
    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, inputFile)!= NULL) {
        int wordLength = strlen(line);
        if (wordLength > 0 && line[wordLength - 1] == '\n') {
            line[wordLength - 1] = '\0';
        }
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int i;
            for (i = 0; i < MAX_WORDS && words[i].word[0]!= '\0'; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    words[i].frequency++;
                    break;
                }
            }
            if (i == MAX_WORDS) {
                if (words[MAX_WORDS - 1].word[0] == '\0') {
                    strcpy(words[MAX_WORDS - 1].word, word);
                    words[MAX_WORDS - 1].frequency = 1;
                }
            }
            word = strtok(NULL, ",.?!;:");
        }
    }
}

void printWords(WordFrequency *words) {
    qsort(words, MAX_WORDS, sizeof(WordFrequency), compareWords);
    printf("Word\tFrequency\n");
    for (int i = 0; i < MAX_WORDS && words[i].word[0]!= '\0'; i++) {
        printf("%s\t%d\n", words[i].word, words[i].frequency);
    }
}

int main() {
    WordFrequency words[MAX_WORDS];
    FILE *inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: unable to open input file.\n");
        return 1;
    }
    readWords(inputFile, words);
    fclose(inputFile);
    printWords(words);
    return 0;
}