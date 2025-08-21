//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 1000000
#define MAX_WORD_LENGTH 100

typedef struct {
    char *word;
    int count;
} WordFrequency;

void loadWords(char *filename, WordFrequency *wordFrequencies) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", filename);
        exit(1);
    }

    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%s", word)!= EOF) {
        word[strcspn(word, "\n")] = '\0'; // remove newline character
        toLowerCase(word);

        int i;
        for (i = 0; i < MAX_WORDS; i++) {
            if (wordFrequencies[i].word == NULL) {
                wordFrequencies[i].word = strdup(word);
                wordFrequencies[i].count = 1;
                break;
            } else if (strcmp(word, wordFrequencies[i].word) == 0) {
                wordFrequencies[i].count++;
                break;
            }
        }

        if (i == MAX_WORDS) {
            printf("Warning: maximum number of words reached\n");
        }
    }

    fclose(file);
}

void printWordFrequencies(WordFrequency *wordFrequencies) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (wordFrequencies[i].word!= NULL) {
            printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].count);
        }
    }
}

void toLowerCase(char *word) {
    int i;
    for (i = 0; word[i]!= '\0'; i++) {
        word[i] = tolower(word[i]);
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    char inputFilename[MAX_WORD_LENGTH];
    strcpy(inputFilename, argv[1]);

    char outputFilename[MAX_WORD_LENGTH];
    strcpy(outputFilename, argv[2]);

    WordFrequency wordFrequencies[MAX_WORDS];
    loadWords(inputFilename, wordFrequencies);

    FILE *outputFile = fopen(outputFilename, "w");
    if (outputFile == NULL) {
        printf("Error opening file: %s\n", outputFilename);
        exit(1);
    }

    printWordFrequencies(wordFrequencies);

    fclose(outputFile);

    return 0;
}