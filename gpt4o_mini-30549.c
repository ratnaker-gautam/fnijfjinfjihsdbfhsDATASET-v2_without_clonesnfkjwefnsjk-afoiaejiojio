//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

// Function Declarations
void to_lowercase(char *str);
void process_line(char *line, WordCount *word_counts, int *word_count);
void sort_word_counts(WordCount *word_counts, int word_count);
void print_word_counts(WordCount *word_counts, int word_count);
void free_word_counts(WordCount *word_counts);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    WordCount *word_counts = malloc(MAX_WORDS * sizeof(WordCount));
    if (!word_counts) {
        perror("Memory allocation failed");
        fclose(file);
        return EXIT_FAILURE;
    }

    int word_count = 0;
    char line[MAX_LINE_LENGTH];

    // Read lines from the file
    while (fgets(line, sizeof(line), file)) {
        process_line(line, word_counts, &word_count);
    }

    fclose(file);

    // Sort and print the word counts
    sort_word_counts(word_counts, word_count);
    print_word_counts(word_counts, word_count);

    // Free the allocated memory
    free_word_counts(word_counts);
    
    return EXIT_SUCCESS;
}

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

void process_line(char *line, WordCount *word_counts, int *word_count) {
    char *token = strtok(line, " \t\n");
    while (token != NULL) {
        to_lowercase(token);
        
        // Check if the word already exists in the array
        int found = 0;
        for (int i = 0; i < *word_count; i++) {
            if (strcmp(word_counts[i].word, token) == 0) {
                word_counts[i].count++;
                found = 1;
                break;
            }
        }

        // If the word is new, add it to the list
        if (!found && *word_count < MAX_WORDS) {
            strncpy(word_counts[*word_count].word, token, MAX_WORD_LENGTH);
            word_counts[*word_count].count = 1;
            (*word_count)++;
        }

        token = strtok(NULL, " \t\n");
    }
}

void sort_word_counts(WordCount *word_counts, int word_count) {
    for (int i = 0; i < word_count - 1; i++) {
        for (int j = i + 1; j < word_count; j++) {
            if (word_counts[i].count < word_counts[j].count || 
                (word_counts[i].count == word_counts[j].count && 
                strcmp(word_counts[i].word, word_counts[j].word) > 0)) {
                // Swap word counts
                WordCount temp = word_counts[i];
                word_counts[i] = word_counts[j];
                word_counts[j] = temp;
            }
        }
    }
}

void print_word_counts(WordCount *word_counts, int word_count) {
    printf("%-20s %s\n", "Word", "Count");
    printf("-----------------------------------\n");
    for (int i = 0; i < word_count; i++) {
        printf("%-20s %d\n", word_counts[i].word, word_counts[i].count);
    }
}

void free_word_counts(WordCount *word_counts) {
    free(word_counts);
}