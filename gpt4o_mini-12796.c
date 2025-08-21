//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1000
#define MAX_LINE_LENGTH 200
#define MAX_SUMMARY_LINES 5

/* Function Declarations */
void getText(char *text);
int countSentences(const char *text);
void extractSentences(const char *text, char sentences[][MAX_LINE_LENGTH]);
void summarizeText(char sentences[][MAX_LINE_LENGTH], int numSentences, char summary[][MAX_LINE_LENGTH], int *summaryLineCount);
void displaySummary(char summary[][MAX_LINE_LENGTH], int summaryLineCount);

int main() {
    char text[MAX_TEXT_LENGTH];
    char sentences[MAX_TEXT_LENGTH][MAX_LINE_LENGTH];
    char summary[MAX_SUMMARY_LINES][MAX_LINE_LENGTH];
    int numSentences, summaryLineCount = 0;

    printf("Welcome to the C Text Summarizer!\n");
    
    // Get the text input from the user
    getText(text);

    // Count the sentences in the text
    numSentences = countSentences(text);
    if (numSentences == 0) {
        printf("Oh no! No sentences were found in the provided text.\n");
        return 1; // Exit program due to no valid input
    }

    // Extract sentences into an array
    extractSentences(text, sentences);
    
    // Create a summary of the extracted sentences
    summarizeText(sentences, numSentences, summary, &summaryLineCount);

    // Display the summary
    displaySummary(summary, summaryLineCount);

    return 0;
}

// Function to get text input from the user
void getText(char *text) {
    printf("Please enter your text (end input with EOF, e.g., Ctrl+D in Linux):\n");
    fgets(text, MAX_TEXT_LENGTH, stdin);
}

// Function to count the number of sentences in the text
int countSentences(const char *text) {
    int count = 0;
    const char *ptr = text;

    while (*ptr) {
        if (*ptr == '.' || *ptr == '?' || *ptr == '!') {
            count++;
        }
        ptr++;
    }
    return count;
}

// Function to extract sentences from the text into an array
void extractSentences(const char *text, char sentences[][MAX_LINE_LENGTH]) {
    const char *start = text;
    char *end;
    int index = 0;

    while ((end = strpbrk(start, ".!?")) != NULL && index < MAX_TEXT_LENGTH) {
        size_t length = end - start + 1; // include punctuation
        strncpy(sentences[index], start, length);
        sentences[index][length] = '\0'; // null-terminate
        start = end + 1; // move to the next sentence
        index++;
    }
}

// Function to summarize the text by extracting important sentences
void summarizeText(char sentences[][MAX_LINE_LENGTH], int numSentences, char summary[][MAX_LINE_LENGTH], int *summaryLineCount) {
    // For simplicity, let's just take the first few sentences as a summary
    for (int i = 0; i < numSentences && *summaryLineCount < MAX_SUMMARY_LINES; i++) {
        strcpy(summary[*summaryLineCount], sentences[i]);
        (*summaryLineCount)++;
    }
}

// Function to display the summarized text
void displaySummary(char summary[][MAX_LINE_LENGTH], int summaryLineCount) {
    printf("\n--- Summary of the text ---\n");
    for (int i = 0; i < summaryLineCount; i++) {
        printf("%d. %s\n", i + 1, summary[i]);
    }
}