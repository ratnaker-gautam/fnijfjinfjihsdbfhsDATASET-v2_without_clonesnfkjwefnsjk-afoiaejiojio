//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 20
#define MAX_SENTENCE_LENGTH 100
#define SENTIMENT_THRESHOLD 0.5

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

typedef struct {
    WordCount positive;
    WordCount negative;
    WordCount neutral;
} Sentiment;

Sentiment initializeSentiment() {
    Sentiment sentiment;
    memset(&sentiment, 0, sizeof(Sentiment));
    return sentiment;
}

void addWord(Sentiment* sentiment, char* word, int count) {
    if (count > 0) {
        if (isupper(word[0])) {
            strcpy(sentiment->positive.word, word);
            sentiment->positive.count += count;
        } else if (islower(word[0])) {
            strcpy(sentiment->negative.word, word);
            sentiment->negative.count += count;
        } else {
            strcpy(sentiment->neutral.word, word);
            sentiment->neutral.count += count;
        }
    }
}

double calculateSentimentScore(Sentiment sentiment) {
    double positiveScore = sentiment.positive.count;
    double negativeScore = sentiment.negative.count;
    double neutralScore = sentiment.neutral.count;

    return (positiveScore - negativeScore) / (positiveScore + negativeScore + neutralScore);
}

bool isPositiveSentiment(double score) {
    return score >= SENTIMENT_THRESHOLD;
}

void printSentimentAnalysis(Sentiment sentiment, double score) {
    printf("Positive words: %s (%d)\n", sentiment.positive.word, sentiment.positive.count);
    printf("Negative words: %s (%d)\n", sentiment.negative.word, sentiment.negative.count);
    printf("Neutral words: %s (%d)\n", sentiment.neutral.word, sentiment.neutral.count);
    printf("Sentiment score: %.2f\n", score);

    if (isPositiveSentiment(score)) {
        printf("Overall sentiment: Positive\n");
    } else {
        printf("Overall sentiment: Negative\n");
    }
}

int main() {
    char input[MAX_SENTENCE_LENGTH];
    Sentiment sentiment = initializeSentiment();

    printf("Enter a sentence:\n");
    fgets(input, MAX_SENTENCE_LENGTH, stdin);

    char* word = strtok(input, " ");
    while (word!= NULL) {
        int count = 1;
        if (strlen(word) > MAX_WORD_LENGTH) {
            count = strlen(word) / MAX_WORD_LENGTH;
        }

        addWord(&sentiment, word, count);

        word = strtok(NULL, " ");
    }

    double score = calculateSentimentScore(sentiment);
    printSentimentAnalysis(sentiment, score);

    return 0;
}