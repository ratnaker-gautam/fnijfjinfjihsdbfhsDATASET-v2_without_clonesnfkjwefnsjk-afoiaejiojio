//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define maximum lengths for sentences and summaries
#define MAX_SENTENCES 100
#define MAX_LENGTH 512
#define MAX_SUMMARY_LENGTH 2048

// Struct to hold sentences
typedef struct {
    char text[MAX_LENGTH];
} Sentence;

// Function to count the number of sentences in the input
int count_sentences(char *input) {
    int count = 0;
    char *token = strtok(input, ".!?");
    while (token != NULL) {
        count++;
        token = strtok(NULL, ".!?");
    }
    return count;
}

// Function to extract sentences from the input
void extract_sentences(char *input, Sentence *sentences, int count) {
    char *token = strtok(input, ".!?");
    for (int i = 0; i < count && token != NULL; i++) {
        strncpy(sentences[i].text, token, MAX_LENGTH);
        sentences[i].text[MAX_LENGTH - 1] = '\0'; // Null terminate
        token = strtok(NULL, ".!?");
    }
}

// Function to generate a summary based on the sentences
void summarize(Sentence *sentences, int count, char *summary) {
    // Simple heuristic: choose the first sentence of every two
    strcpy(summary, "Summary:\n");

    for (int i = 0; i < count; i++) {
        if (i % 2 == 0) {
            strcat(summary, sentences[i].text);
            strcat(summary, ". ");
        }
    }
}

// Main function
int main() {
    char input[MAX_SUMMARY_LENGTH];
    Sentence sentences[MAX_SENTENCES];
    char summary[MAX_SUMMARY_LENGTH];

    printf("Enter the text to summarize (end with EOF signal):\n");

    // Read input from stdin until EOF
    size_t inputLength = 0;
    while (fgets(input + inputLength, sizeof(input) - inputLength, stdin) != NULL) {
        inputLength += strlen(input + inputLength);
        if (inputLength >= MAX_SUMMARY_LENGTH - 1) {
            break; // Prevent overflow
        }
    }

    // Replace newline characters to properly count and extract sentences
    for (size_t i = 0; i < inputLength; i++) {
        if (input[i] == '\n') {
            input[i] = ' '; // Replace with space
        }
    }
    input[inputLength] = '\0'; // Null terminate

    // Count the number of sentences
    int sentenceCount = count_sentences(input);
    if (sentenceCount == 0) {
        printf("No sentences found to summarize.\n");
        return 1;
    }

    // Reset input pointer and extract sentences
    char tempInput[MAX_SUMMARY_LENGTH];
    strcpy(tempInput, input);
    extract_sentences(tempInput, sentences, sentenceCount);

    // Create summary
    summarize(sentences, sentenceCount, summary);
    
    // Display summary
    printf("%s\n", summary);

    return 0;
}