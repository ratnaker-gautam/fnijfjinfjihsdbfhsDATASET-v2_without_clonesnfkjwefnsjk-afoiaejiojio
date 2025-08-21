//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareStrings(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void printWordFrequencies(WordFrequency *frequencies, int numWords) {
    qsort(frequencies, numWords, sizeof(WordFrequency), compareStrings);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", frequencies[i].word, frequencies[i].count);
    }
}

int main() {
    FILE *resumeFile;
    char line[MAX_WORD_LENGTH];
    char *token;
    WordFrequency frequencies[MAX_WORDS];
    int numWords = 0;

    resumeFile = fopen("resume.txt", "r");

    if (resumeFile == NULL) {
        printf("Error opening resume file.\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, resumeFile)!= NULL) {
        token = strtok(line, ",.!?;:\"'");

        while (token!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Maximum number of words exceeded.\n");
                return 1;
            }

            strcpy(frequencies[numWords].word, token);
            frequencies[numWords].count++;
            numWords++;

            token = strtok(NULL, ",.!?;:\"'");
        }
    }

    fclose(resumeFile);

    printWordFrequencies(frequencies, numWords);

    return 0;
}