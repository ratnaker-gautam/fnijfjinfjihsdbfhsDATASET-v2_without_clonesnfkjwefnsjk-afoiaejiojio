//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 100
#define MAX_LINE_LENGTH 256
#define KEYWORD_COUNT 5

// Struct to hold the summary of lines based on keywords
typedef struct {
    char *keyword;
    char *summary;
} KeywordSummary;

void initializeKeywordSummaries(KeywordSummary summaries[], const char *keywords[], int count) {
    for (int i = 0; i < count; i++) {
        summaries[i].keyword = strdup(keywords[i]);
        summaries[i].summary = strdup(""); // Initialize empty summary
    }
}

void freeKeywordSummaries(KeywordSummary summaries[], int count) {
    for (int i = 0; i < count; i++) {
        free(summaries[i].keyword);
        free(summaries[i].summary);
    }
}

void processLine(const char *line, KeywordSummary summaries[], int count) {
    for (int i = 0; i < count; i++) {
        if (strstr(line, summaries[i].keyword) != NULL) {
            // Concatenate the line to the summary if the keyword is found
            strcat(summaries[i].summary, line);
            strcat(summaries[i].summary, "\n"); // New line for better readability
            break; // Only store in the first matched keyword
        }
    }
}

void printSummaries(KeywordSummary summaries[], int count) {
    printf("\nSummarized Information:\n");
    for (int i = 0; i < count; i++) {
        printf("Keyword: %s\nSummary:\n%s\n", summaries[i].keyword, summaries[i].summary);
    }
}

int main() {
    FILE *file;
    char *filename = "input.txt"; // Input file containing text to summarize
    char *keywords[KEYWORD_COUNT] = { "C programming", "Linux", "functions", "memory", "syntax" };
    KeywordSummary summaries[KEYWORD_COUNT];
    
    initializeKeywordSummaries(summaries, keywords, KEYWORD_COUNT);

    // Open the file for reading
    file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    char line[MAX_LINE_LENGTH];
    // Read the file line by line
    while (fgets(line, sizeof(line), file)) {
        processLine(line, summaries, KEYWORD_COUNT);
    }

    fclose(file); // Close the file after reading

    // Print the summarized results
    printSummaries(summaries, KEYWORD_COUNT);

    freeKeywordSummaries(summaries, KEYWORD_COUNT); // Free allocated memory

    return 0;
}