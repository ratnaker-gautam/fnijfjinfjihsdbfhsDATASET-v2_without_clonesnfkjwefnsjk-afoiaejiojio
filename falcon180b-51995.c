//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000000
#define WORD_LENGTH 100

typedef struct {
    char word[WORD_LENGTH];
    int frequency;
} WordFrequency;

void readFile(FILE* file, WordFrequency* wordFrequencies) {
    char line[WORD_LENGTH];
    while (fgets(line, WORD_LENGTH, file)!= NULL) {
        char* word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int i;
            for (i = 0; i < strlen(word); i++) {
                word[i] = tolower(word[i]);
            }
            WordFrequency* frequency = NULL;
            int found = 0;
            for (i = 0; i < MAX_WORDS &&!found; i++) {
                if (strcmp(wordFrequencies[i].word, word) == 0) {
                    frequency = &wordFrequencies[i];
                    found = 1;
                }
            }
            if (!found) {
                if (i >= MAX_WORDS) {
                    printf("Maximum number of words reached.\n");
                    exit(1);
                }
                strcpy(frequency->word, word);
                frequency->frequency = 1;
            } else {
                frequency->frequency++;
            }
            word = strtok(NULL, ",.?!;:");
        }
    }
}

void writeFile(FILE* file, WordFrequency* wordFrequencies) {
    fprintf(file, "Word\tFrequency\n");
    for (int i = 0; i < MAX_WORDS; i++) {
        if (wordFrequencies[i].frequency > 0) {
            fprintf(file, "%s\t%d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
        }
    }
}

int main() {
    FILE* inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }
    WordFrequency wordFrequencies[MAX_WORDS];
    readFile(inputFile, wordFrequencies);
    fclose(inputFile);

    FILE* outputFile = fopen("output.txt", "w");
    if (outputFile == NULL) {
        printf("Error opening output file.\n");
        exit(1);
    }
    writeFile(outputFile, wordFrequencies);
    fclose(outputFile);

    return 0;
}