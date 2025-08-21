//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_WORD_LENGTH 50
#define MAX_WORDS 1000

// Structure to hold word and its frequency
typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

// Function to compare two WordFrequency structs for sorting
int compare(const void *a, const void *b) {
    WordFrequency *word1 = (WordFrequency *)a;
    WordFrequency *word2 = (WordFrequency *)b;
    return word2->frequency - word1->frequency; // Sort in descending order
}

// Function to tokenize a line into words
int tokenize_line(char *line, WordFrequency *wordFreqArray) {
    char *token = strtok(line, " .,;:!?\n");
    int totalWords = 0;

    while (token != NULL) {
        // Check if the word already exists in the array
        int found = 0;
        for (int i = 0; i < totalWords; i++) {
            if (strcmp(wordFreqArray[i].word, token) == 0) {
                wordFreqArray[i].frequency++;
                found = 1;
                break;
            }
        }
        // If the word is new, add it to the array
        if (!found && totalWords < MAX_WORDS) {
            strcpy(wordFreqArray[totalWords].word, token);
            wordFreqArray[totalWords].frequency = 1;
            totalWords++;
        }
        token = strtok(NULL, " .,;:!?\n");
    }

    return totalWords;
}

// Function to read a file and count word frequencies
void count_word_frequencies(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open file");
        return;
    }

    WordFrequency wordFreqArray[MAX_WORDS];
    int totalWords = 0;

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        totalWords += tokenize_line(line, wordFreqArray);
    }

    fclose(file);

    // Sort the word frequencies
    qsort(wordFreqArray, totalWords, sizeof(WordFrequency), compare);

    // Print results
    printf("Word Frequencies:\n");
    for (int i = 0; i < totalWords; i++) {
        printf("%s: %d\n", wordFreqArray[i].word, wordFreqArray[i].frequency);
    }
}

// Function to export word frequencies to a file
void export_frequencies(const char *outputFilename, WordFrequency *wordFreqArray, int count) {
    FILE *file = fopen(outputFilename, "w");
    if (!file) {
        perror("Unable to open output file");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s: %d\n", wordFreqArray[i].word, wordFreqArray[i].frequency);
    }

    fclose(file);
    printf("Word frequencies exported to %s\n", outputFilename);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <input_file> [output_file]\n", argv[0]);
        return 1;
    }

    const char *inputFile = argv[1];
    WordFrequency wordFreqArray[MAX_WORDS];
    int totalWords = 0;

    count_word_frequencies(inputFile);

    // Check for an optional output file
    if (argc == 3) {
        const char *outputFile = argv[2];
        export_frequencies(outputFile, wordFreqArray, totalWords);
    }

    return 0;
}