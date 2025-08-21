//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 1000
#define MAX_LINE_LENGTH 10000
#define MAX_WORDS 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

typedef struct {
    WordCount words[MAX_WORDS];
    int numWords;
} WordFrequency;

void addWord(WordFrequency *freq, char *word) {
    int i;
    for (i = 0; i < freq->numWords; i++) {
        if (strcmp(freq->words[i].word, word) == 0) {
            freq->words[i].count++;
            return;
        }
    }
    if (freq->numWords >= MAX_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        exit(1);
    }
    strcpy(freq->words[freq->numWords].word, word);
    freq->words[freq->numWords].count = 1;
    freq->numWords++;
}

void printFrequency(WordFrequency freq) {
    int i;
    for (i = 0; i < freq.numWords; i++) {
        printf("%s: %d\n", freq.words[i].word, freq.words[i].count);
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    WordFrequency freq = {0};
    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        exit(1);
    }
    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Unable to open file.\n");
        exit(1);
    }
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        int len = strlen(line);
        char *word = strtok(line, ",.!?;:");
        while (word!= NULL) {
            int wordLen = strlen(word);
            if (wordLen > MAX_WORD_LENGTH) {
                printf("Error: Word length exceeds maximum limit.\n");
                exit(1);
            }
            word[wordLen-1] = '\0';
            addWord(&freq, word);
            word = strtok(NULL, ",.!?;:");
        }
    }
    fclose(file);
    printFrequency(freq);
    return 0;
}