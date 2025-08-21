//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char *word;
    int sentiment;
} SentimentWord;

SentimentWord sentimentWords[MAX_WORDS];
int wordCount = 0;

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to load sentiment words from a file
void loadSentimentWords(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open sentiment words file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_WORD_LENGTH * 2];
    while (fgets(line, sizeof(line), file)) {
        char *word = strtok(line, " ");
        char *score = strtok(NULL, " ");
        if (word && score) {
            sentimentWords[wordCount].word = strdup(word);
            sentimentWords[wordCount].sentiment = atoi(score);
            wordCount++;
        }
    }
    fclose(file);
}

// Function to analyze sentiment in a given text
int analyzeSentiment(const char *text) {
    int sentimentScore = 0;
    char inputText[MAX_WORD_LENGTH * 100];
    strcpy(inputText, text);
    toLowerCase(inputText);

    char *word = strtok(inputText, " ");
    while (word != NULL) {
        for (int i = 0; i < wordCount; i++) {
            if (strcmp(word, sentimentWords[i].word) == 0) {
                sentimentScore += sentimentWords[i].sentiment;
                break;
            }
        }
        word = strtok(NULL, " ");
    }

    return sentimentScore;
}

// Function to categorize sentiment score
const char* categorizeSentiment(int score) {
    if (score > 0) {
        return "Positive Sentiment";
    } else if (score < 0) {
        return "Negative Sentiment";
    } else {
        return "Neutral Sentiment";
    }
}

// Main program
int main() {
    loadSentimentWords("sentiment_words.txt");

    char inputText[1000];
    printf("Enter text for sentiment analysis:\n");
    fgets(inputText, sizeof(inputText), stdin);
    
    // Remove newline character from input
    inputText[strcspn(inputText, "\n")] = 0;

    int sentimentScore = analyzeSentiment(inputText);
    printf("Sentiment Score: %d\n", sentimentScore);
    printf("Sentiment Result: %s\n", categorizeSentiment(sentimentScore));

    // Free allocated memory for words
    for (int i = 0; i < wordCount; i++) {
        free(sentimentWords[i].word);
    }

    return 0;
}