//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: future-proof
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORDS 1000
#define MAX_LENGTH 100

// Function prototypes
void loadSentimentWords(const char *filename, char words[][MAX_LENGTH], int *count);
int analyzeSentiment(const char *text, char positiveWords[][MAX_LENGTH], int positiveCount,
                     char negativeWords[][MAX_LENGTH], int negativeCount);
void tokenize(char *text, char tokens[][MAX_LENGTH], int *tokenCount);
int isWordInList(const char *word, char wordList[][MAX_LENGTH], int count);

int main() {
    // Input text and sentiment word files
    char *positiveFile = "positive.txt";
    char *negativeFile = "negative.txt";
    char *inputText = "I love programming but I dislike bugs.";

    // Arrays to hold the sentiment words
    char positiveWords[MAX_WORDS][MAX_LENGTH];
    char negativeWords[MAX_WORDS][MAX_LENGTH];
    int positiveCount = 0, negativeCount = 0;

    // Load sentiment words
    loadSentimentWords(positiveFile, positiveWords, &positiveCount);
    loadSentimentWords(negativeFile, negativeWords, &negativeCount);

    // Analyze the input text
    int result = analyzeSentiment(inputText, positiveWords, positiveCount, negativeWords, negativeCount);
    
    if (result > 0) {
        printf("The sentiment is positive.\n");
    } else if (result < 0) {
        printf("The sentiment is negative.\n");
    } else {
        printf("The sentiment is neutral.\n");
    }

    return 0;
}

// Load words from a file into an array
void loadSentimentWords(const char *filename, char words[][MAX_LENGTH], int *count) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open sentiment words file");
        exit(EXIT_FAILURE);
    }
    
    while (fgets(words[*count], MAX_LENGTH, file) && *count < MAX_WORDS) {
        // Remove newline character if present
        size_t len = strlen(words[*count]);
        if (len > 0 && words[*count][len - 1] == '\n') {
            words[*count][len - 1] = '\0';
        }
        (*count)++;
    }
    
    fclose(file);
}

// Analyze the sentiment of the input text
int analyzeSentiment(const char *text, char positiveWords[][MAX_LENGTH], int positiveCount,
                     char negativeWords[][MAX_LENGTH], int negativeCount) {
    char tokens[MAX_WORDS][MAX_LENGTH];
    int tokenCount = 0;
    
    // Tokenize the input text
    tokenize((char *)text, tokens, &tokenCount);
    
    int positiveScore = 0;
    int negativeScore = 0;

    // Analyze each token
    for (int i = 0; i < tokenCount; i++) {
        if (isWordInList(tokens[i], positiveWords, positiveCount)) {
            positiveScore++;
        } else if (isWordInList(tokens[i], negativeWords, negativeCount)) {
            negativeScore++;
        }
    }
    
    // Return sentiment outcome
    return positiveScore - negativeScore;
}

// Tokenize the text into words
void tokenize(char *text, char tokens[][MAX_LENGTH], int *tokenCount) {
    char *token = strtok(text, " ");
    while (token && *tokenCount < MAX_WORDS) {
        strncpy(tokens[*tokenCount], token, MAX_LENGTH - 1);
        tokens[*tokenCount][MAX_LENGTH - 1] = '\0'; // Ensure null termination
        (*tokenCount)++;
        token = strtok(NULL, " ");
    }
}

// Check if a word is in the list of sentiment words
int isWordInList(const char *word, char wordList[][MAX_LENGTH], int count) {
    for (int i = 0; i < count; i++) {
        if (strcmp(word, wordList[i]) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}