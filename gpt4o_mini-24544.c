//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1000
#define MAX_LINE_LENGTH 100
#define MAX_SUMMARY_LENGTH 100

// A structure to hold the text and its summaries
typedef struct {
    char text[MAX_TEXT_LENGTH];
    char summary[MAX_SUMMARY_LENGTH][MAX_LINE_LENGTH];
    int summaryCount;
} TextSummarizer;

// Function declarations
void inputText(TextSummarizer *ts);
void generateSummary(TextSummarizer *ts);
void displaySummary(const TextSummarizer *ts);
void clearBuffer();

// Main function
int main() {
    TextSummarizer ts;
    ts.summaryCount = 0;

    printf("Welcome to the Text Summarizer!\n");
    
    inputText(&ts);

    generateSummary(&ts);
    
    displaySummary(&ts);
    
    return 0;
}

// Input text from the user
void inputText(TextSummarizer *ts) {
    printf("Please enter the text for summarization (up to %d characters):\n", MAX_TEXT_LENGTH);
    fgets(ts->text, MAX_TEXT_LENGTH, stdin);
}

// Generate summary by selecting key lines from the text
void generateSummary(TextSummarizer *ts) {
    char *line;
    char *token;
    int lineCount = 0;

    line = strtok(ts->text, "\n");
    while (line != NULL && lineCount < 5) { // Limit summary to 5 lines
        token = strtok(line, " ");
        if (token != NULL) {
            // A simple heuristic: Select every sixth line
            if (lineCount % 6 == 0) {
                strcpy(ts->summary[ts->summaryCount++], line);
            }
        }
        line = strtok(NULL, "\n");
        lineCount++;
    }
}

// Display the generated summary
void displaySummary(const TextSummarizer *ts) {
    printf("\n--- Summary ---\n");
    for (int i = 0; i < ts->summaryCount; i++) {
        printf("%s\n", ts->summary[i]);
    }
}

// Clear buffer function to handle input more smoothly
void clearBuffer() {
    while (getchar() != '\n');
}