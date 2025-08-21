//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 100
#define MAX_LINE_LENGTH 256

// Function to read a file and store lines in an array
int read_file(const char *filename, char lines[MAX_LINES][MAX_LINE_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        return -1;
    }

    int line_count = 0;
    while (line_count < MAX_LINES && fgets(lines[line_count], MAX_LINE_LENGTH, file)) {
        line_count++;
    }

    fclose(file);
    return line_count;
}

// Function to summarize text based on keyword frequency
void summarize_text(char lines[MAX_LINES][MAX_LINE_LENGTH], int line_count) {
    char *keywords[] = {"important", "summary", "data", "result", "findings", "analysis", "conclusion", NULL};
    int keyword_count[sizeof(keywords) / sizeof(keywords[0]) - 1] = {0};

    // Count occurrences of each keyword
    for (int i = 0; i < line_count; i++) {
        for (int j = 0; keywords[j]; j++) {
            if (strstr(lines[i], keywords[j])) {
                keyword_count[j]++;
            }
        }
    }

    // Print the summary based on keyword frequency
    printf("\nSummary of Key Findings:\n");
    for (int j = 0; keywords[j]; j++) {
        if (keyword_count[j] > 0) {
            printf("- The keyword \"%s\" appeared %d times.\n", keywords[j], keyword_count[j]);
        }
    }
}

// Function to display the original text with line numbers
void display_original_text(char lines[MAX_LINES][MAX_LINE_LENGTH], int line_count) {
    printf("\nOriginal Text:\n");
    for (int i = 0; i < line_count; i++) {
        printf("%d: %s", i + 1, lines[i]);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char lines[MAX_LINES][MAX_LINE_LENGTH];
    int line_count = read_file(argv[1], lines);
    if (line_count < 0) {
        return EXIT_FAILURE; // Read error
    }

    display_original_text(lines, line_count);
    summarize_text(lines, line_count);

    return EXIT_SUCCESS;
}