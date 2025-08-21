//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define NUM_SENTIMENTS 6
#define SENTIMENT_FILE "sentiments.txt"

typedef struct {
    char *word;
    int score;
} SentimentWord;

SentimentWord sentiments[NUM_SENTIMENTS] = {{"happy", 1}, {"sad", -1}, {"angry", -1}, {"excited", 1}, {"bored", -1}, {"confused", 0}};

int getSentimentScore(char *sentence) {
    int score = 0;
    int i;

    for (i = 0; i < NUM_SENTIMENTS; i++) {
        SentimentWord *sentiment = &sentiments[i];
        char *word = strtok(sentence, " ");

        while (word!= NULL) {
            if (strcmp(word, sentiment->word) == 0) {
                score += sentiment->score;
                break;
            }

            word = strtok(NULL, " ");
        }
    }

    return score;
}

int main() {
    FILE *sentimentFile;
    char line[MAX_SENTENCE_LENGTH];
    char *sentimentLine = NULL;
    size_t sentimentLineSize = 0;

    sentimentFile = fopen(SENTIMENT_FILE, "r");

    if (sentimentFile == NULL) {
        printf("Error opening sentiment file.\n");
        return 1;
    }

    while (getline(&sentimentLine, &sentimentLineSize, sentimentFile)!= -1) {
        char *sentiment = strtok(sentimentLine, ",");

        while (sentiment!= NULL) {
            printf("%s (%d)\n", sentiment, getSentimentScore(sentiment));
            sentiment = strtok(NULL, ",");
        }

        printf("\n");
    }

    free(sentimentLine);
    fclose(sentimentFile);

    return 0;
}