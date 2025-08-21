//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_SIZE 10000
#define MAX_SENTENCES 100
#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

// This structure will hold the sentences and their corresponding scoring data
typedef struct {
    char sentences[MAX_SENTENCES][MAX_TEXT_SIZE];
    int score[MAX_SENTENCES];
    int count;
} Summary;

// Function to convert a string to lowercase to ensure case insensitivity
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to split the input text into sentences
void splitIntoSentences(char *text, Summary *summary) {
    char *sentence = strtok(text, ".");
    while (sentence != NULL) {
        strcpy(summary->sentences[summary->count], sentence);
        summary->count++;
        sentence = strtok(NULL, ".");
    }
}

// Function to calculate the score of a sentence based on word frequency
void calculateSentenceScores(Summary *summary, char *keywords[]) {
    for (int i = 0; i < summary->count; i++) {
        for (int j = 0; keywords[j] != NULL; j++) {
            char temp[MAX_WORD_LENGTH];
            strcpy(temp, keywords[j]);
            toLowerCase(temp);
            
            char *token = strtok(summary->sentences[i], " ");
            while (token != NULL) {
                if (strcmp(token, temp) == 0) {
                    summary->score[i]++;
                }
                token = strtok(NULL, " ");
            }
        }
    }
}

// Function to output the summarized text based on sentence scores
void outputSummary(Summary *summary, int threshold) {
    printf("\n--- Text Summary ---\n");
    for (int i = 0; i < summary->count; i++) {
        if (summary->score[i] >= threshold) {
            printf("%s.\n", summary->sentences[i]);
        }
    }
}

int main() {
    char text[MAX_TEXT_SIZE];
    printf("Welcome to the Text Summarizer!\n");
    printf("Please enter the text for summarization (end input with Ctrl+D):\n");

    // Capture input text from standard input
    size_t len = 0;
    ssize_t read;
    while ((read = getline(&text, &len, stdin)) != -1) {
        // Input is followed by a newline character
    }

    if (text[0] == '\0') {
        printf("No text provided for summarization. Exiting...\n");
        return 1;
    }

    // Initializing summary structure
    Summary summary;
    summary.count = 0;

    // Splitting input text into sentences
    splitIntoSentences(text, &summary);

    // Define keywords for scoring
    char *keywords[MAX_WORDS] = {"important", "summary", "text", "analysis", "information", NULL};

    // Calculate sentence scores based on keywords
    calculateSentenceScores(&summary, keywords);

    // Generate summary output
    outputSummary(&summary, 1); // Change threshold to filter important sentences

    printf("\nThank you for using the Text Summarizer! Have a wonderful day!\n");
    
    // Free the allocated memory for input text, if using dynamic memory in real applications
    free(text);
    
    return 0;
}