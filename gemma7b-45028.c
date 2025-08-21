//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: shape shifting
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define SENTIMENT_ANALYSIS_API_VERSION "1.0"
#define MAX_SENTIMENT_ANALYSIS_WORDS 1024

typedef struct SentimentAnalysisWord {
    char word[MAX_SENTIMENT_ANALYSIS_WORDS];
    int sentiment;
} SentimentAnalysisWord;

SentimentAnalysisWord sentimentAnalysisWordArray[MAX_SENTIMENT_ANALYSIS_WORDS];

void sentimentAnalysisWordArrayInitialize() {
    for (int i = 0; i < MAX_SENTIMENT_ANALYSIS_WORDS; i++) {
        sentimentAnalysisWordArray[i].word[0] = '\0';
        sentimentAnalysisWordArray[i].sentiment = 0;
    }
}

void sentimentAnalysisWordArrayAddWord(char *word, int sentiment) {
    for (int i = 0; i < MAX_SENTIMENT_ANALYSIS_WORDS; i++) {
        if (sentimentAnalysisWordArray[i].word[0] == '\0') {
            strcpy(sentimentAnalysisWordArray[i].word, word);
            sentimentAnalysisWordArray[i].sentiment = sentiment;
            return;
        }
    }

    printf("Error: Sentiment analysis word array is full.\n");
}

int sentimentAnalysisWordArrayGetSentiment(char *word) {
    for (int i = 0; i < MAX_SENTIMENT_ANALYSIS_WORDS; i++) {
        if (strcmp(sentimentAnalysisWordArray[i].word, word) == 0) {
            return sentimentAnalysisWordArray[i].sentiment;
        }
    }

    return -1;
}

int main() {
    sentimentAnalysisWordArrayInitialize();

    sentimentAnalysisWordArrayAddWord("Happy", 1);
    sentimentAnalysisWordArrayAddWord("Sad", -1);
    sentimentAnalysisWordArrayAddWord("Angry", -2);
    sentimentAnalysisWordArrayAddWord("Surprised", 2);

    int sentiment = sentimentAnalysisWordArrayGetSentiment("Happy");
    printf("Sentiment of 'Happy': %d\n", sentiment);

    sentiment = sentimentAnalysisWordArrayGetSentiment("Sad");
    printf("Sentiment of 'Sad': %d\n", sentiment);

    sentiment = sentimentAnalysisWordArrayGetSentiment("Angry");
    printf("Sentiment of 'Angry': %d\n", sentiment);

    sentiment = sentimentAnalysisWordArrayGetSentiment("Surprised");
    printf("Sentiment of 'Surprised': %d\n", sentiment);

    return 0;
}