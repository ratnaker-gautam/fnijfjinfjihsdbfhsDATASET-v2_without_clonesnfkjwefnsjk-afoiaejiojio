//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define constant values
#define MAX_LINES 1000
#define MAX_LINE_LENGTH 256
#define SUMMARY_RATIO 0.3

// Function prototypes
void read_text(const char *filename, char lines[MAX_LINES][MAX_LINE_LENGTH], int *line_count);
int word_count(const char *line);
void summarize_text(char lines[MAX_LINES][MAX_LINE_LENGTH], int line_count, int *summary_count, char summary[MAX_LINES][MAX_LINE_LENGTH]);
void print_summary(char summary[MAX_LINES][MAX_LINE_LENGTH], int summary_count);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char lines[MAX_LINES][MAX_LINE_LENGTH];
    int line_count = 0;

    read_text(argv[1], lines, &line_count);

    int summary_count = (int)(line_count * SUMMARY_RATIO);
    char summary[MAX_LINES][MAX_LINE_LENGTH];

    summarize_text(lines, line_count, &summary_count, summary);
    print_summary(summary, summary_count);

    return EXIT_SUCCESS;
}

// Function to read text file into lines
void read_text(const char *filename, char lines[MAX_LINES][MAX_LINE_LENGTH], int *line_count) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        exit(EXIT_FAILURE);
    }

    while (fgets(lines[*line_count], MAX_LINE_LENGTH, file) && *line_count < MAX_LINES) {
        (*line_count)++;
    }

    fclose(file);
}

// Function to count words in a line
int word_count(const char *line) {
    int count = 0;
    char *temp = strdup(line); // create a temporary copy of line
    char *word = strtok(temp, " \n\t");
    while (word != NULL) {
        count++;
        word = strtok(NULL, " \n\t");
    }
    free(temp); // free temporary copy
    return count;
}

// Function to summarize the text
void summarize_text(char lines[MAX_LINES][MAX_LINE_LENGTH], int line_count, int *summary_count, char summary[MAX_LINES][MAX_LINE_LENGTH]) {
    int summary_index = 0;
    int lines_to_pick = (*summary_count < line_count) ? *summary_count : line_count;

    for (int i = 0; i < lines_to_pick; i++) {
        int current_word_count = word_count(lines[i]);
        
        // Select the line for summary based on a simple heuristic
        if (current_word_count > 5) { // Arbitrary threshold for word count
            strncpy(summary[summary_index], lines[i], MAX_LINE_LENGTH);
            summary_index++;
        }
    }
    
    *summary_count = summary_index; // update the actual count of summary lines
}

// Function to print the summary
void print_summary(char summary[MAX_LINES][MAX_LINE_LENGTH], int summary_count) {
    printf("Summary:\n");
    for (int i = 0; i < summary_count; i++) {
        printf("%s", summary[i]);
    }
}