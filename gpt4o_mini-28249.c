//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: safe
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256
#define MAX_KEYWORDS 20

typedef struct {
    char *word;
    int sentiment; // 1 for positive, -1 for negative, 0 for neutral
} Keyword;

// Function to convert string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to initialize keywords
void initializeKeywords(Keyword *keywords) {
    keywords[0].word = "happy"; keywords[0].sentiment = 1;
    keywords[1].word = "joy"; keywords[1].sentiment = 1;
    keywords[2].word = "love"; keywords[2].sentiment = 1;
    keywords[3].word = "excellent"; keywords[3].sentiment = 1;
    keywords[4].word = "bad"; keywords[4].sentiment = -1;
    keywords[5].word = "sad"; keywords[5].sentiment = -1;
    keywords[6].word = "hate"; keywords[6].sentiment = -1;
    keywords[7].word = "terrible"; keywords[7].sentiment = -1;
    // Neutral words
    keywords[8].word = "okay"; keywords[8].sentiment = 0;
    keywords[9].word = "fine"; keywords[9].sentiment = 0;
    keywords[10].word = "average"; keywords[10].sentiment = 0;
}

// Function to analyze sentiment
int analyzeSentiment(char *input, Keyword *keywords, int keywordCount) {
    char *token = strtok(input, " ");
    int sentimentScore = 0;

    while (token != NULL) {
        toLowerCase(token);
        for (int i = 0; i < keywordCount; i++) {
            if (strcmp(token, keywords[i].word) == 0) {
                sentimentScore += keywords[i].sentiment;
                break;
            }
        }
        token = strtok(NULL, " ");
    }

    return sentimentScore;
}

// Function to display sentiment result
void displaySentimentResult(int sentimentScore) {
    if (sentimentScore > 0) {
        printf("The sentiment of the input is Positive!\n");
    } else if (sentimentScore < 0) {
        printf("The sentiment of the input is Negative!\n");
    } else {
        printf("The sentiment of the input is Neutral!\n");
    }
}

int main() {
    Keyword keywords[MAX_KEYWORDS];
    initializeKeywords(keywords);

    char input[MAX_INPUT_SIZE];
    printf("Enter a sentence for sentiment analysis:\n");
    fgets(input, MAX_INPUT_SIZE, stdin);

    // Remove the newline character if present
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    int sentimentScore = analyzeSentiment(input, keywords, MAX_KEYWORDS);
    displaySentimentResult(sentimentScore);

    return 0;
}