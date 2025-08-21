//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 100
#define MAX_WORDS 500

// Function to count the number of words in a line
int word_count(const char *line) {
    int count = 0;
    const char *pos = line;

    while (*pos) {
        // Skip leading whitespace
        while (*pos && (*pos == ' ' || *pos == '\t')) pos++;
        // If we found a word
        if (*pos) {
            count++;
            // Move to the end of the word
            while (*pos && (*pos != ' ' && *pos != '\t')) pos++;
        }
    }
    return count;
}

// Function to read a file and count occurrences of each word
void count_words(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    char *words[MAX_WORDS];
    int word_frequency[MAX_WORDS] = {0};
    int total_words = 0;

    while (fgets(line, sizeof(line), file) != NULL) {
        char *word = strtok(line, " \t\n");
        while (word != NULL) {
            int found = 0;
            // Check if word is already counted
            for (int i = 0; i < total_words; i++) {
                if (strcmp(words[i], word) == 0) {
                    word_frequency[i]++;
                    found = 1;
                    break;
                }
            }
            // If it's a new word, add it to the list
            if (!found && total_words < MAX_WORDS) {
                words[total_words] = strdup(word);
                word_frequency[total_words]++;
                total_words++;
            }
            word = strtok(NULL, " \t\n");
        }
    }
    
    // Print the word frequency table
    printf("\nWord Frequency in '%s':\n", filename);
    printf("%-15s %s\n", "Word", "Frequency");
    printf("--------------------------\n");
    for (int i = 0; i < total_words; i++) {
        printf("%-15s %d\n", words[i], word_frequency[i]);
        free(words[i]); // free the dynamically allocated memory
    }

    fclose(file);
}

// Function to find the longest word in the file
void find_longest_word(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    char longest_word[MAX_WORD_LENGTH] = "";
    
    while (fgets(line, sizeof(line), file) != NULL) {
        char *word = strtok(line, " \t\n");
        while (word != NULL) {
            if (strlen(word) > strlen(longest_word)) {
                strcpy(longest_word, word);
            }
            word = strtok(NULL, " \t\n");
        }
    }
    
    printf("\nLongest word in '%s': %s\n", filename, longest_word);
    
    fclose(file);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];

    // Count words in the file
    count_words(filename);
    
    // Find the longest word in the file
    find_longest_word(filename);
    
    return EXIT_SUCCESS;
}