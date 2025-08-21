//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKEN_LENGTH 100
#define MAX_TOKENS 1000

typedef struct {
    char token[MAX_TOKEN_LENGTH];
    int sentiment; // 1 for positive, -1 for negative, 0 for neutral
} SentimentToken;

SentimentToken sentimentWords[] = {
    {"happy", 1},
    {"joy", 1},
    {"love", 1},
    {"great", 1},
    {"excellent", 1},
    {"bad", -1},
    {"sad", -1},
    {"hate", -1},
    {"terrible", -1},
    {"awful", -1},
    {"ok", 0},
    {"fine", 0},
};

#define SENTIMENT_WORDS_COUNT (sizeof(sentimentWords) / sizeof(sentimentWords[0]))

void tokenize(char *text, char tokens[MAX_TOKENS][MAX_TOKEN_LENGTH], int *count) {
    char *token = strtok(text, " ,.!?;\n");
    *count = 0;

    while (token != NULL) {
        strncpy(tokens[*count], token, MAX_TOKEN_LENGTH);
        (*count)++;
        token = strtok(NULL, " ,.!?;\n");
    }
}

int getSentiment(const char *word) {
    for (int i = 0; i < SENTIMENT_WORDS_COUNT; i++) {
        if (strcmp(word, sentimentWords[i].token) == 0) {
            return sentimentWords[i].sentiment;
        }
    }
    return 0; // Neutral sentiment if not found
}

void analyzeSentiment(const char *text) {
    char tokens[MAX_TOKENS][MAX_TOKEN_LENGTH];
    int tokenCount = 0;

    tokenize(text, tokens, &tokenCount);

    int sentimentScore = 0;

    for (int i = 0; i < tokenCount; i++) {
        sentimentScore += getSentiment(tokens[i]);
    }

    if (sentimentScore > 0) {
        printf("Overall Sentiment: Positive\n");
    } else if (sentimentScore < 0) {
        printf("Overall Sentiment: Negative\n");
    } else {
        printf("Overall Sentiment: Neutral\n");
    }
}

int main() {
    char text[1024];

    printf("Enter a text for sentiment analysis:\n");
    if (fgets(text, sizeof(text), stdin) != NULL) {
        analyzeSentiment(text);
    } else {
        printf("Error reading input.\n");
    }

    return 0;
}