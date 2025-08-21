//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 100
#define MAX_WORDS 100

// Structures to hold sentiment data
typedef struct {
    char word[MAX_WORD_LENGTH];
    int sentiment; // Positive: 1, Negative: -1, Neutral: 0
} SentimentWord;

typedef struct {
    SentimentWord words[MAX_WORDS];
    int count;
} SentimentDatabase;

// Function prototypes
void loadSentimentDatabase(SentimentDatabase *db);
void analyzeSentiment(const char *text, SentimentDatabase *db);
void tokenizeText(const char *text, char tokens[][MAX_WORD_LENGTH], int *tokenCount);
int getSentimentValue(const char *word, SentimentDatabase *db);
void printSentimentSummary(int positiveCount, int negativeCount, int neutralCount);

int main() {
    printf("Whoa! A Sentiment Analysis Tool!? \n\n");
    SentimentDatabase db;
    db.count = 0;
    
    loadSentimentDatabase(&db);

    char inputText[MAX_LINE_LENGTH];
    printf("Please input some text for sentiment analysis (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(inputText, MAX_LINE_LENGTH, stdin);
        if (strcmp(inputText, "exit\n") == 0) {
            break; // Exit loop on 'exit' command
        }
        analyzeSentiment(inputText, &db);
    }

    printf("Thank you for using the Sentiment Analysis Tool!\n");
    return 0;
}

void loadSentimentDatabase(SentimentDatabase *db) {
    // Prepopulating the sentiment database with some default values
    printf("Loading sentiment words into the database!\n");

    // Sample words
    const char *sampleWords[] = {
        "happy", "joy", "excellent", "bad", "sad", "terrible", "neutral", "fine", "good", "awesome"
    };
    const int sampleSentiments[] = {
        1, 1, 1, -1, -1, -1, 0, 1, 1, 1
    };

    for (int i = 0; i < 10; i++) {
        strcpy(db->words[i].word, sampleWords[i]);
        db->words[i].sentiment = sampleSentiments[i];
        db->count++;
    }

    printf("Loaded %d sentiment words!\n", db->count);
}

void analyzeSentiment(const char *text, SentimentDatabase *db) {
    char tokens[MAX_WORDS][MAX_WORD_LENGTH];
    int tokenCount = 0;
    
    tokenizeText(text, tokens, &tokenCount);
    
    int positiveCount = 0, negativeCount = 0, neutralCount = 0;

    printf("Analyzing the sentiment of the input: \"%s\"\n", text);
    
    for (int i = 0; i < tokenCount; i++) {
        int sentimentValue = getSentimentValue(tokens[i], db);
        
        if (sentimentValue > 0) {
            positiveCount++;
            printf("Found positive word: %s\n", tokens[i]);
        } else if (sentimentValue < 0) {
            negativeCount++;
            printf("Found negative word: %s\n", tokens[i]);
        } else {
            neutralCount++;
            printf("Found neutral word: %s\n", tokens[i]);
        }
    }

    printSentimentSummary(positiveCount, negativeCount, neutralCount);
}

void tokenizeText(const char *text, char tokens[][MAX_WORD_LENGTH], int *tokenCount) {
    char *token = strtok(text, " \n");
    *tokenCount = 0;

    while (token != NULL && *tokenCount < MAX_WORDS) {
        strncpy(tokens[*tokenCount], token, MAX_WORD_LENGTH);
        tokens[*tokenCount][MAX_WORD_LENGTH - 1] = '\0'; // Null-terminate to avoid overflow
        (*tokenCount)++;
        token = strtok(NULL, " \n");
    }
}

int getSentimentValue(const char *word, SentimentDatabase *db) {
    for (int i = 0; i < db->count; i++) {
        if (strcasecmp(word, db->words[i].word) == 0) {
            return db->words[i].sentiment;
        }
    }
    return 0; // No sentiment found, considered neutral
}

void printSentimentSummary(int positiveCount, int negativeCount, int neutralCount) {
    printf("\nSentiment Analysis Summary:\n");
    printf("Positive words: %d\n", positiveCount);
    printf("Negative words: %d\n", negativeCount);
    printf("Neutral words: %d\n", neutralCount);
    
    if (positiveCount > negativeCount) {
        printf("Overall: Positive Sentiment detected! Wow!\n");
    } else if (negativeCount > positiveCount) {
        printf("Overall: Negative Sentiment detected! Oh no!\n");
    } else {
        printf("Overall: Neutral Sentiment detected! Hmmm...\n");
    }
}