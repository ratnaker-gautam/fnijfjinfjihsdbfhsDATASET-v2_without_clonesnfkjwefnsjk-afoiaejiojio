//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCES 100
#define MAX_LENGTH 1000
#define MAX_WORDS 100

// Function prototypes
void extractSentences(const char *text, char sentences[MAX_SENTENCES][MAX_LENGTH], int *sentenceCount);
int countWords(const char *sentence);
void sortSentencesByWordCount(char sentences[MAX_SENTENCES][MAX_LENGTH], int sentenceCount);
void printSummary(char sentences[MAX_SENTENCES][MAX_LENGTH], int sentenceCount, int summaryLength);

int main() {
    char text[MAX_LENGTH * MAX_SENTENCES];
    char sentences[MAX_SENTENCES][MAX_LENGTH];
    int sentenceCount = 0;
    
    // Get user input
    printf("Enter text for summarization (max 1000 characters):\n");
    fgets(text, sizeof(text), stdin);
    
    // Extract sentences from the input text
    extractSentences(text, sentences, &sentenceCount);

    // Sort sentences by the number of words they contain
    sortSentencesByWordCount(sentences, sentenceCount);

    // Print the summary
    int summaryLength = sentenceCount > 5 ? 5 : sentenceCount; // Limit summary to 5 sentences
    printf("\nSummary:\n");
    printSummary(sentences, summaryLength, summaryLength);
    
    return 0;
}

// Extract sentences from the given text
void extractSentences(const char *text, char sentences[MAX_SENTENCES][MAX_LENGTH], int *sentenceCount) {
    char *token;
    char textCopy[MAX_LENGTH * MAX_SENTENCES];
    
    // Copy text to avoid modifying the original
    strcpy(textCopy, text);
    token = strtok(textCopy, ".!?"); // Delimiter characters for sentences
    while (token != NULL && (*sentenceCount) < MAX_SENTENCES) {
        // Remove leading and trailing spaces
        char *temp = token;
        while (isspace(*temp)) temp++;
        strcpy(sentences[*sentenceCount], temp);
        (*sentenceCount)++;
        token = strtok(NULL, ".!?");
    }
}

// Count words in a sentence
int countWords(const char *sentence) {
    int count = 0;
    const char *ptr = sentence;
    int inWord = 0;

    while (*ptr != '\0') {
        if (isspace(*ptr)) {
            inWord = 0;
        } else {
            if (inWord == 0) {
                count++;
                inWord = 1;
            }
        }
        ptr++;
    }
    return count;
}

// Sort sentences by the number of words they contain in descending order
void sortSentencesByWordCount(char sentences[MAX_SENTENCES][MAX_LENGTH], int sentenceCount) {
    for (int i = 0; i < sentenceCount - 1; i++) {
        for (int j = 0; j < sentenceCount - i - 1; j++) {
            if (countWords(sentences[j]) < countWords(sentences[j + 1])) {
                char temp[MAX_LENGTH];
                strcpy(temp, sentences[j]);
                strcpy(sentences[j], sentences[j + 1]);
                strcpy(sentences[j + 1], temp);
            }
        }
    }
}

// Print the summary based on the sorted sentences
void printSummary(char sentences[MAX_SENTENCES][MAX_LENGTH], int summaryLength, int totalSentences) {
    for (int i = 0; i < summaryLength; i++) {
        if (strlen(sentences[i]) > 0) {
            printf("%s.\n", sentences[i]); // Print each sentence in the summary with a period
        }
    }
}