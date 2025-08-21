//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compare(const void *a, const void *b) {
    WordCount *wc1 = (WordCount *)a;
    WordCount *wc2 = (WordCount *)b;
    return wc2->count - wc1->count; // Sort in descending order
}

int main() {
    FILE *file;
    char buffer[MAX_WORD_LENGTH];
    WordCount words[MAX_WORDS];
    int wordCount = 0;

    // Open the file for reading.
    file = fopen("input.txt", "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file.\n");
        return 1;
    }

    // Read words from the file.
    while (fscanf(file, "%99s", buffer) == 1) {
        // Convert to lowercase to ensure case-insensitivity
        for (int i = 0; buffer[i]; i++) {
            buffer[i] = tolower(buffer[i]);
        }

        // Check if the word already exists in the list
        int found = 0;
        for (int i = 0; i < wordCount; i++) {
            if (strcmp(words[i].word, buffer) == 0) {
                words[i].count++;
                found = 1;
                break;
            }
        }

        // If the word is not found, add it to the list
        if (!found && wordCount < MAX_WORDS) {
            strcpy(words[wordCount].word, buffer);
            words[wordCount].count = 1;
            wordCount++;
        }
    }

    // Close the file
    fclose(file);

    // Sort the words by frequency
    qsort(words, wordCount, sizeof(WordCount), compare);

    // Print the words and their counts
    printf("Word Frequency Count:\n");
    printf("----------------------\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Optionally, write the output to a file
    FILE *outputFile = fopen("word_frequency_output.txt", "w");
    if (outputFile != NULL) {
        fprintf(outputFile, "Word Frequency Count:\n");
        fprintf(outputFile, "----------------------\n");
        for (int i = 0; i < wordCount; i++) {
            fprintf(outputFile, "%s: %d\n", words[i].word, words[i].count);
        }
        fclose(outputFile);
    } else {
        fprintf(stderr, "Could not open output file for writing.\n");
    }

    return 0;
}