//Falcon-180B DATASET v1.0 Category: File handling ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char *word;
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *word1 = (WordFrequency*)a;
    WordFrequency *word2 = (WordFrequency*)b;
    return strcmp(word1->word, word2->word);
}

void readWords(FILE *file, WordFrequency *wordFrequencies, int *numWords) {
    char line[MAX_LINE_LENGTH];
    char *word;
    int wordLength;
    char *lineStart;
    int i;

    while (fgets(line, MAX_LINE_LENGTH, file)) {
        lineStart = line;
        while ((word = strtok(lineStart, " \t\n\r\f\v"))!= NULL) {
            wordLength = strlen(word);
            if (wordLength > MAX_WORD_LENGTH) {
                printf("Error: Word '%s' is too long.\n", word);
                exit(1);
            }
            for (i = 0; i < *numWords; i++) {
                if (strcmp(wordFrequencies[i].word, word) == 0) {
                    wordFrequencies[i].frequency++;
                    break;
                }
            }
            if (i == *numWords) {
                if (*numWords >= MAX_WORD_LENGTH) {
                    printf("Error: Too many words.\n");
                    exit(1);
                }
                wordFrequencies[*numWords].word = strdup(word);
                wordFrequencies[*numWords].frequency = 1;
                (*numWords)++;
            }
        }
    }
}

void writeWords(FILE *file, WordFrequency *wordFrequencies, int numWords) {
    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);
    for (int i = 0; i < numWords; i++) {
        fprintf(file, "%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }
}

int main(int argc, char **argv) {
    if (argc < 3) {
        printf("Usage: %s input_file output_file\n", argv[0]);
        return 1;
    }
    FILE *inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        printf("Error: Could not open input file '%s'.\n", argv[1]);
        return 1;
    }
    FILE *outputFile = fopen(argv[2], "w");
    if (outputFile == NULL) {
        printf("Error: Could not open output file '%s'.\n", argv[2]);
        fclose(inputFile);
        return 1;
    }
    WordFrequency *wordFrequencies = malloc(MAX_WORD_LENGTH * sizeof(WordFrequency));
    int numWords = 0;
    readWords(inputFile, wordFrequencies, &numWords);
    writeWords(outputFile, wordFrequencies, numWords);
    fclose(inputFile);
    fclose(outputFile);
    free(wordFrequencies);
    return 0;
}