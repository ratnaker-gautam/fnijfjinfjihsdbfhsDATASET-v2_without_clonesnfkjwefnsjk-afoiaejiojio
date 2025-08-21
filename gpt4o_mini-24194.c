//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: configurable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_KEYWORDS 100
#define MAX_TEXT_LENGTH 1000

// Structure to hold keywords
typedef struct {
    char positive[MAX_KEYWORDS][50];
    int posCount;
    char negative[MAX_KEYWORDS][50];
    int negCount;
} SentimentKeywords;

// Function to load keywords from configuration
void loadKeywords(SentimentKeywords* keywords) {
    // Example keywords - You can add more or change as needed
    const char* posKeywords[] = { "good", "happy", "love", "great", "excellent", "wonderful", "positive" };
    const char* negKeywords[] = { "bad", "sad", "hate", "terrible", "awful", "negative", "angry" };

    // Load positive keywords
    keywords->posCount = sizeof(posKeywords) / sizeof(posKeywords[0]);
    for (int i = 0; i < keywords->posCount; i++) {
        strcpy(keywords->positive[i], posKeywords[i]);
    }

    // Load negative keywords
    keywords->negCount = sizeof(negKeywords) / sizeof(negKeywords[0]);
    for (int i = 0; i < keywords->negCount; i++) {
        strcpy(keywords->negative[i], negKeywords[i]);
    }
}

// Function to normalize text to lowercase
void normalizeText(char* text) {
    for (int i = 0; text[i]; i++) {
        text[i] = tolower(text[i]);
    }
}

// Function to analyze the sentiment of the given text
void analyzeSentiment(char* text, SentimentKeywords* keywords) {
    char* token = strtok(text, " ,.!?;");
    int positiveCount = 0;
    int negativeCount = 0;

    while (token != NULL) {
        for (int i = 0; i < keywords->posCount; i++) {
            if (strcmp(token, keywords->positive[i]) == 0) {
                positiveCount++;
            }
        }
        for (int i = 0; i < keywords->negCount; i++) {
            if (strcmp(token, keywords->negative[i]) == 0) {
                negativeCount++;
            }
        }
        token = strtok(NULL, " ,.!?;");
    }

    printf("Positive words: %d\n", positiveCount);
    printf("Negative words: %d\n", negativeCount);

    if (positiveCount > negativeCount) {
        printf("Sentiment: Positive\n");
    } else if (negativeCount > positiveCount) {
        printf("Sentiment: Negative\n");
    } else {
        printf("Sentiment: Neutral\n");
    }
}

int main() {
    SentimentKeywords keywords;
    loadKeywords(&keywords);

    char text[MAX_TEXT_LENGTH];

    printf("Enter the text for sentiment analysis:\n");
    fgets(text, MAX_TEXT_LENGTH, stdin);

    // Remove newline character from the end of the input text
    text[strcspn(text, "\n")] = 0;

    normalizeText(text);
    analyzeSentiment(text, &keywords);

    return 0;
}