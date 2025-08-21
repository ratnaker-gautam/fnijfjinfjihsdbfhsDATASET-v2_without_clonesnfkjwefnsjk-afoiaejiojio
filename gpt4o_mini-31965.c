//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 100
#define MAX_WORDS 500

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to count the frequency of each word in the text
void countWordFrequency(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file %s for reading.\n", filename);
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    char *words[MAX_WORDS];
    int frequencies[MAX_WORDS] = {0};
    int wordCount = 0;

    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, " \n");
        while (token != NULL) {
            // Convert the token to lowercase
            toLowerCase(token);
            
            // Check if the word is already in the list
            int found = 0;
            for (int i = 0; i < wordCount; i++) {
                if (strcmp(words[i], token) == 0) {
                    frequencies[i]++;
                    found = 1;
                    break;
                }
            }

            // If the word is not found, add it to the list
            if (!found && wordCount < MAX_WORDS) {
                words[wordCount] = malloc((strlen(token) + 1) * sizeof(char));
                if (words[wordCount] == NULL) {
                    fprintf(stderr, "Memory allocation failed\n");
                    exit(EXIT_FAILURE);
                }
                strcpy(words[wordCount], token);
                frequencies[wordCount] = 1;
                wordCount++;
            }

            token = strtok(NULL, " \n");
        }
    }

    fclose(file);

    // Print the word frequencies
    printf("Word Frequency Counts:\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", words[i], frequencies[i]);
        free(words[i]); // Free the allocated memory
    }
}

// Function to sort words based on their frequencies
int compare(const void *a, const void *b) {
    return (*(int *)b - *(int *)a); // Sort in descending order
}

void sortAndDisplayFrequencies(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file %s for reading.\n", filename);
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    char *words[MAX_WORDS];
    int frequencies[MAX_WORDS] = {0};
    int wordCount = 0;

    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, " \n");
        while (token != NULL) {
            toLowerCase(token);
            int found = 0;
            for (int i = 0; i < wordCount; i++) {
                if (strcmp(words[i], token) == 0) {
                    frequencies[i]++;
                    found = 1;
                    break;
                }
            }
            if (!found && wordCount < MAX_WORDS) {
                words[wordCount] = malloc((strlen(token) + 1) * sizeof(char));
                if (words[wordCount] == NULL) {
                    fprintf(stderr, "Memory allocation failed\n");
                    exit(EXIT_FAILURE);
                }
                strcpy(words[wordCount], token);
                frequencies[wordCount] = 1;
                wordCount++;
            }
            token = strtok(NULL, " \n");
        }
    }

    fclose(file);

    // Create an array of indices for sorting
    int indices[MAX_WORDS];
    for (int i = 0; i < wordCount; i++) {
        indices[i] = i;
    }

    // Sort the indices based on frequencies
    qsort(indices, wordCount, sizeof(int), compare);

    // Print the sorted word frequencies
    printf("\nSorted Word Frequency Counts:\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", words[indices[i]], frequencies[indices[i]]);
        free(words[indices[i]]); // Free the allocated memory
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    countWordFrequency(argv[1]);
    sortAndDisplayFrequencies(argv[1]);

    return EXIT_SUCCESS;
}