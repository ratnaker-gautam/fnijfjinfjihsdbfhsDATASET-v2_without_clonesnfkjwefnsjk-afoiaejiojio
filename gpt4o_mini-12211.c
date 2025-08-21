//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_SUMMARY_LENGTH 512

// Function prototypes
int count_words(const char *line);
int count_sentences(const char *line);
void summarize_text(const char *filename);

int main(void) {
    const char *filename = "text.txt"; // Change this to your text file
    summarize_text(filename);
    return 0;
}

// Function to count words in a line
int count_words(const char *line) {
    int count = 0;
    char *token;
    char *line_copy = strdup(line); // Create a modifiable copy of the string

    token = strtok(line_copy, " \t\n"); // Split using spaces, tabs, and newlines
    while (token != NULL) {
        if (strlen(token) > 0) {
            count++;
        }
        token = strtok(NULL, " \t\n");
    }
    free(line_copy); // Clean up
    return count;
}

// Function to count sentences based on punctuation
int count_sentences(const char *line) {
    int count = 0;
    for (const char *ptr = line; *ptr != '\0'; ptr++) {
        if (*ptr == '.' || *ptr == '!' || *ptr == '?') {
            count++;
        }
    }
    return count;
}

// Function to generate a simple summary from the text file
void summarize_text(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    int total_words = 0;
    int total_sentences = 0;
    char summary[MAX_SUMMARY_LENGTH] = "";

    // Reading lines and analyzing content
    while (fgets(line, sizeof(line), file)) {
        total_words += count_words(line);
        total_sentences += count_sentences(line);

        // Creating a simple summary by appending first few sentences
        if (strlen(summary) < MAX_SUMMARY_LENGTH - strlen(line)) {
            strncat(summary, line, strcspn(line, "\n") + 1); // Add line without newline
        }
    }
    
    fclose(file);

    // Output results
    printf("Summary:\n%s\n", summary);
    printf("Total Words: %d\n", total_words);
    printf("Total Sentences: %d\n", total_sentences);
}