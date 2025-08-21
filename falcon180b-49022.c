//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_NUM_WORDS 1000

typedef struct {
    char* word;
    int frequency;
} WordFrequency;

int compareWords(const void* a, const void* b) {
    WordFrequency* wordA = (WordFrequency*)a;
    WordFrequency* wordB = (WordFrequency*)b;
    return strcmp(wordA->word, wordB->word);
}

void printWordFrequencies(WordFrequency* wordFrequencies, int numWords) {
    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }
}

int main() {
    FILE* fp;
    char line[MAX_LINE_SIZE];
    char* token;
    WordFrequency wordFrequencies[MAX_NUM_WORDS];
    int numWords = 0;

    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        token = strtok(line, ",.?!;:-_\"'");
        while (token!= NULL) {
            if (numWords >= MAX_NUM_WORDS) {
                printf("Maximum number of words exceeded\n");
                exit(1);
            }
            wordFrequencies[numWords].word = strdup(token);
            wordFrequencies[numWords].frequency = 1;
            numWords++;
            token = strtok(NULL, ",.?!;:-_\"'");
        }
    }

    fclose(fp);
    printWordFrequencies(wordFrequencies, numWords);

    return 0;
}