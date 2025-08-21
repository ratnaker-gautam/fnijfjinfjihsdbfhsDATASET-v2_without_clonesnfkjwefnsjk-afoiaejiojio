//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void readResume(FILE *fp, WordFrequency *frequencies) {
    char line[MAX_WORD_LENGTH];
    char *word;
    WordFrequency *currWord = frequencies;

    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        word = strtok(line, " ");

        while (word!= NULL) {
            if (currWord - frequencies >= MAX_WORDS) {
                printf("Error: too many unique words in resume.\n");
                exit(1);
            }

            strcpy(currWord->word, word);
            currWord->count = 1;
            currWord++;

            word = strtok(NULL, " ");
        }
    }
}

void printFrequencies(WordFrequency *frequencies) {
    int i;

    for (i = 0; i < MAX_WORDS; i++) {
        if (frequencies[i].count > 0) {
            printf("%s: %d\n", frequencies[i].word, frequencies[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    FILE *fp;
    WordFrequency frequencies[MAX_WORDS];

    if (argc!= 2) {
        printf("Usage: %s <resume_file>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");

    if (fp == NULL) {
        printf("Error: could not open resume file.\n");
        return 1;
    }

    readResume(fp, frequencies);
    fclose(fp);

    printFrequencies(frequencies);

    return 0;
}