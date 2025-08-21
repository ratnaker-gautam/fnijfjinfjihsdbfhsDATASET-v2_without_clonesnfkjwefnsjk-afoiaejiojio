//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

// Structure to store words
typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} Word;

// Function to compare two words (for sorting)
int compareWords(const void *a, const void *b) {
    const Word *wordA = (const Word *)a;
    const Word *wordB = (const Word *)b;

    return strcmp(wordA->word, wordB->word);
}

// Function to read input file and store words in an array
void readInputFile(const char *filename, Word words[]) {
    FILE *inputFile = fopen(filename, "r");

    if (inputFile == NULL) {
        printf("Error: Could not open input file '%s'\n", filename);
        exit(1);
    }

    char line[MAX_WORD_LEN];
    int numWords = 0;

    while (fgets(line, MAX_WORD_LEN, inputFile)!= NULL) {
        // Remove newline character from end of line
        line[strcspn(line, "\n")] = '\0';

        // Split line into words
        char *word = strtok(line, ",.?!;:");

        while (word!= NULL) {
            // Check if word is already in array
            int i;
            for (i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    break;
                }
            }

            // Add new word to array
            if (i == numWords) {
                strcpy(words[numWords].word, word);
                words[numWords].count = 1;
                numWords++;
            }

            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(inputFile);
}

// Function to print word frequency table
void printFrequencyTable(const Word words[], int numWords) {
    qsort(words, numWords, sizeof(Word), compareWords);

    printf("Word\tFrequency\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s input_file output_file\n", argv[0]);
        return 1;
    }

    Word words[MAX_WORDS];
    int numWords = 0;

    readInputFile(argv[1], words);
    printFrequencyTable(words, numWords);

    return 0;
}