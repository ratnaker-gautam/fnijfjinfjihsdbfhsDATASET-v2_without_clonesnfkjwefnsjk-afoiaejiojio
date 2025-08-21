//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 256
#define MAX_WORDS 10
#define WORD_LENGTH 32

// Function to remove leading and trailing whitespaces
char *strip_whitespace(char *str) {
    char *start = str;
    char *end = str;

    while (*start && isspace(*start)) {
        start++;
    }

    if (*start == '\0') {
        return start;
    }

    end = start;

    while (*++end && !isspace(*end)) {}

    *end = '\0';

    return start;
}

// Function to split a line into words
int split_line_into_words(char line[], char words[][WORD_LENGTH], int *num_words) {
    int i = 0;
    char *token = strtok(line, " ");

    while (token != NULL && i < MAX_WORDS) {
        strcpy(words[i], token);
        token = strtok(NULL, " ");
        i++;
    }

    *num_words = i;

    return i;
}

// Function to process a line
void process_line(char line[]) {
    char words[MAX_WORDS][WORD_LENGTH];
    int num_words;

    // Remove leading and trailing whitespaces
    line = strip_whitespace(line);

    // Split line into words
    if (split_line_into_words(line, words, &num_words) > 0) {
        // Process the words
        for (int i = 0; i < num_words; i++) {
            // Your processing logic goes here
            // For example, print the words
            printf("Word %d: %s\n", i + 1, words[i]);
        }
    } else {
        // Handle empty lines or errors
        printf("Error processing line: %s\n", line);
    }
}

int main() {
    char line[MAX_LINE_LENGTH];

    // Your main processing loop goes here
    while (fgets(line, MAX_LINE_LENGTH, stdin) != NULL) {
        process_line(line);
    }

    return 0;
}