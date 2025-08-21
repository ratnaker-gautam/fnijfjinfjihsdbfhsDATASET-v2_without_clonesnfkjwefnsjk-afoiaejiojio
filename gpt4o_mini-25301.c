//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 1000
#define MAX_LENGTH 256

// Function to read data from a file and store it in an array
int readData(const char *filename, char data[][MAX_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Failed to open the file");
        return -1;
    }

    int lineCount = 0;
    while (fgets(data[lineCount], MAX_LENGTH, file) && lineCount < MAX_LINES) {
        lineCount++;
    }

    fclose(file);
    return lineCount;
}

// Function to tokenize the data and count occurrences of each word
void countWords(char data[][MAX_LENGTH], int lineCount, int *wordCount) {
    for (int i = 0; i < lineCount; i++) {
        char *token = strtok(data[i], " \n");
        while (token != NULL) {
            wordCount[(int)token[0]]++;  // Simple hash based on the first character
            token = strtok(NULL, " \n");
        }
    }
}

// Function to display the word counts
void displayWordCounts(int *wordCount) {
    printf("\nWord Frequency Counts:\n");
    for (int i = 0; i < 128; i++) {
        if (wordCount[i] > 0) {
            printf("'%c': %d\n", i, wordCount[i]);
        }
    }
}

// Function to save the results to a new file
void saveResults(const char *outputFilename, int *wordCount) {
    FILE *outputFile = fopen(outputFilename, "w");
    if (outputFile == NULL) {
        perror("Failed to open output file");
        return;
    }

    for (int i = 0; i < 128; i++) {
        if (wordCount[i] > 0) {
            fprintf(outputFile, "'%c': %d\n", i, wordCount[i]);
        }
    }

    fclose(outputFile);
    printf("Results saved to %s\n", outputFilename);
}

int main(int argc, char *argv[]) {
    // Ensure that a filename argument is provided
    if (argc != 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    char data[MAX_LINES][MAX_LENGTH];
    int wordCount[128] = { 0 };  // To track counts of characters from ASCII table

    // Read data from the provided file
    int lineCount = readData(argv[1], data);
    if (lineCount < 0) {
        return 1;  // Error in reading data
    }

    // Count the occurrences of each word
    countWords(data, lineCount, wordCount);

    // Display the results
    displayWordCounts(wordCount);
    
    // Save the results to an output file
    saveResults("word_counts.txt", wordCount);

    return 0;
}