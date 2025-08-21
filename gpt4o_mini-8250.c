//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_SIZE 4096
#define MAX_WORD_SIZE 100
#define MAX_WORDS 1000

void sanitize_input(char* input);
void count_words(char* input, int* word_count);
void list_unique_words(char* input, char unique_words[][MAX_WORD_SIZE], int* unique_count);
void lowercase_string(char* str);
void print_statistics(int word_count, char unique_words[][MAX_WORD_SIZE], int unique_count);

int main() {
    char input[MAX_TEXT_SIZE];
    char unique_words[MAX_WORDS][MAX_WORD_SIZE];
    int word_count = 0;
    int unique_count = 0;

    printf("Enter the text to be analyzed (max %d characters):\n", MAX_TEXT_SIZE);
    if (fgets(input, sizeof(input), stdin) == NULL) {
        fprintf(stderr, "Error reading input. Exiting program for safety.\n");
        exit(EXIT_FAILURE);
    }

    // Sanitize input
    sanitize_input(input);
    printf("Sanitized Input:\n%s\n", input);

    // Count words
    count_words(input, &word_count);
    printf("Total word count: %d\n", word_count);

    // List unique words
    list_unique_words(input, unique_words, &unique_count);
    printf("Unique words found: %d\n", unique_count);

    // Print statistics
    print_statistics(word_count, unique_words, unique_count);

    return 0;
}

void sanitize_input(char* input) {
    // Ensure input is clean and only contains printable characters
    for (int i = 0; input[i] != '\0'; i++) {
        if (!isprint((unsigned char)input[i]) && input[i] != '\n') {
            input[i] = ' ';
        }
    }
    // Remove multiple spaces
    char* p = input;
    while (*p) {
        if (*p == ' ' && *(p + 1) == ' ') {
            memmove(p, p + 1, strlen(p));
        } else {
            p++;
        }
    }
}

void count_words(char* input, int* word_count) {
    char* token = strtok(input, " \n");
    while (token != NULL) {
        (*word_count)++;
        token = strtok(NULL, " \n");
    }
}

void list_unique_words(char* input, char unique_words[][MAX_WORD_SIZE], int* unique_count) {
    char* token;
    char word[MAX_WORD_SIZE];

    // Process input to find unique words
    token = strtok(input, " \n");
    while (token != NULL) {
        lowercase_string(token);
        strcpy(word, token); // Make a copy to avoid altering strtok's input

        // Check if word is already in the unique list
        int is_duplicate = 0;
        for (int i = 0; i < *unique_count; i++) {
            if (strcmp(word, unique_words[i]) == 0) {
                is_duplicate = 1;
                break;
            }
        }

        // If not a duplicate, add to unique words
        if (!is_duplicate) {
            strcpy(unique_words[*unique_count], word);
            (*unique_count)++;
        }
        token = strtok(NULL, " \n");
    }
}

void lowercase_string(char* str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char) str[i]);
    }
}

void print_statistics(int word_count, char unique_words[][MAX_WORD_SIZE], int unique_count) {
    printf("\n--- Text Analysis Statistics ---\n");
    printf("Total words: %d\n", word_count);
    printf("Total unique words: %d\n", unique_count);
    printf("List of unique words:\n");

    for (int i = 0; i < unique_count; i++) {
        printf("%s\n", unique_words[i]);
    }
    printf("\nEnsure safety and accuracy in textual data processing. No anomalies allowed.\n");
}