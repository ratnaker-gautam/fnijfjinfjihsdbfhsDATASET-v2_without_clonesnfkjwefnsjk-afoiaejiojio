//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 100
#define MAX_WORDS 100

// Function prototypes
void paranoid_read_file(const char *filename);
void paranoid_process_line(char *line);
void paranoid_split_words(char *line, char words[][MAX_WORD_LENGTH], int *word_count);
void paranoid_count_words(char words[][MAX_WORD_LENGTH], int word_count);

int main(int argc, char *argv[]) {
    // Validate the command-line arguments
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Start the paranoid file reading process
    paranoid_read_file(argv[1]);

    return 0;
}

void paranoid_read_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error: Could not open file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];

    // Read the file line-by-line
    while (fgets(line, sizeof(line), file)) {
        // Process the line with caution
        paranoid_process_line(line);
    }

    fclose(file);
}

void paranoid_process_line(char *line) {
    // Check for empty line
    if (strlen(line) == 0) {
        fprintf(stderr, "Warning: Encountered an empty line!\n");
        return;
    }
    
    // Split the line into words with paranoia
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    int word_count = 0;

    paranoid_split_words(line, words, &word_count);
    paranoid_count_words(words, word_count);
}

void paranoid_split_words(char *line, char words[][MAX_WORD_LENGTH], int *word_count) {
    char *token = strtok(line, " \t\n");
    *word_count = 0;

    // Split the line into words cautiously
    while (token != NULL) {
        // Check for word length and boundaries
        if (strlen(token) >= MAX_WORD_LENGTH) {
            fprintf(stderr, "Warning: A word exceeds the maximum length!\n");
        } else if (*word_count >= MAX_WORDS) {
            fprintf(stderr, "Warning: Too many words in this line!\n");
            break;
        } else {
            strcpy(words[*word_count], token);
            (*word_count)++;
        }
        token = strtok(NULL, " \t\n");
    }
}

void paranoid_count_words(char words[][MAX_WORD_LENGTH], int word_count) {
    // Initialize word frequency tracker
    int frequencies[MAX_WORDS] = {0};
    char distinct_words[MAX_WORDS][MAX_WORD_LENGTH];
    int distinct_word_count = 0;
    
    // Count occurrences of words with excessive caution
    for (int i = 0; i < word_count; i++) {
        // Check if the word was already counted
        int found = 0;
        for (int j = 0; j < distinct_word_count; j++) {
            if (strcmp(words[i], distinct_words[j]) == 0) {
                found = 1;
                frequencies[j]++;
                break;
            }
        }

        // If word is new, add it to distinct_words
        if (!found) {
            if (distinct_word_count >= MAX_WORDS) {
                fprintf(stderr, "Warning: Reached maximum distinct word limit!\n");
                break;
            }
            strcpy(distinct_words[distinct_word_count], words[i]);
            frequencies[distinct_word_count] = 1;
            distinct_word_count++;
        }
    }

    // Report the word frequencies with extreme caution
    printf("Word Frequencies:\n");
    for (int i = 0; i < distinct_word_count; i++) {
        printf("'%s': %d times\n", distinct_words[i], frequencies[i]);
    }
}