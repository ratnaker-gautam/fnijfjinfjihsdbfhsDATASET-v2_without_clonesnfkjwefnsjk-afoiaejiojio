//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_SIZE 100
#define MAX_TEXT_SIZE 1000
#define MAX_WORDS 500

typedef struct {
    char *word;
    int sentiment; // 1 for positive, -1 for negative
} SentimentWord;

SentimentWord sentimentWords[MAX_WORDS];
int sentimentWordsCount = 0;

void loadSentimentWords() {
    // Load sample positive words
    sentimentWords[sentimentWordsCount++] = (SentimentWord){"happy", 1};
    sentimentWords[sentimentWordsCount++] = (SentimentWord){"joy", 1};
    sentimentWords[sentimentWordsCount++] = (SentimentWord){"love", 1};
    sentimentWords[sentimentWordsCount++] = (SentimentWord){"excellent", 1};
    sentimentWords[sentimentWordsCount++] = (SentimentWord){"fantastic", 1};
    
    // Load sample negative words
    sentimentWords[sentimentWordsCount++] = (SentimentWord){"sad", -1};
    sentimentWords[sentimentWordsCount++] = (SentimentWord){"hate", -1};
    sentimentWords[sentimentWordsCount++] = (SentimentWord){"terrible", -1};
    sentimentWords[sentimentWordsCount++] = (SentimentWord){"awful", -1};
    sentimentWords[sentimentWordsCount++] = (SentimentWord){"bad", -1};
}

int getSentimentScore(const char *word) {
    for (int i = 0; i < sentimentWordsCount; i++) {
        if (strcmp(sentimentWords[i].word, word) == 0) {
            return sentimentWords[i].sentiment;
        }
    }
    return 0; // Neutral sentiment if not found
}

void analyzeSentiment(const char *text) {
    char *token;
    char tempText[MAX_TEXT_SIZE];
    strcpy(tempText, text);

    // Convert to lowercase for case insensitivity
    for (int i = 0; tempText[i]; i++) {
        tempText[i] = tolower(tempText[i]);
    }

    token = strtok(tempText, " ,.-!?\n");
    
    int score = 0;
    
    while (token != NULL) {
        int sentiment = getSentimentScore(token);
        score += sentiment;
        token = strtok(NULL, " ,.-!?\n");
    }

    // Output the overall sentiment
    if (score > 0) {
        printf("Overall Sentiment is Positive!\n");
    } else if (score < 0) {
        printf("Overall Sentiment is Negative!\n");
    } else {
        printf("Overall Sentiment is Neutral!\n");
    }
}

int main() {
    char inputText[MAX_TEXT_SIZE];

    // Load sentiment words into memory
    loadSentimentWords();

    // Get input from the user
    printf("Enter a text for sentiment analysis: \n");
    fgets(inputText, sizeof(inputText), stdin);

    // Analyze sentiment of the input text
    analyzeSentiment(inputText);

    return 0;
}