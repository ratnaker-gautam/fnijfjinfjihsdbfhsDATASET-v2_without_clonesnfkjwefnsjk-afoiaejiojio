//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_SENTENCE_LENGTH 1000
#define NUM_SENTIMENTS 6

typedef struct {
    char* word;
    int score;
} SentimentWord;

SentimentWord positiveWords[] = {{"happy", 4}, {"love", 3}, {"great", 2}, {"good", 2}, {"awesome", 3}, {"fantastic", 3}, {"excellent", 3}, {"terrific", 3}, {"amazing", 3}, {"incredible", 4}};
SentimentWord negativeWords[] = {{"sad", -4}, {"hate", -3}, {"bad", -2}, {"poor", -2}, {"awful", -3}, {"terrible", -3}, {"horrible", -3}, {"disappointing", -2}, {"upsetting", -2}, {"frustrating", -2}};

int getSentimentScore(char* sentence) {
    int score = 0;
    int numPositiveWords = 0;
    int numNegativeWords = 0;

    char* word = strtok(sentence, " ");
    while (word!= NULL) {
        int i;
        for (i = 0; i < NUM_SENTIMENTS; i++) {
            if (strcmp(word, positiveWords[i].word) == 0) {
                score += positiveWords[i].score;
                numPositiveWords++;
                break;
            } else if (strcmp(word, negativeWords[i].word) == 0) {
                score -= negativeWords[i].score;
                numNegativeWords++;
                break;
            }
        }
        word = strtok(NULL, " ");
    }

    if (numPositiveWords > numNegativeWords) {
        score += 1;
    } else if (numNegativeWords > numPositiveWords) {
        score -= 1;
    }

    return score;
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];

    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    int sentimentScore = getSentimentScore(sentence);

    if (sentimentScore > 0) {
        printf("The sentiment of the sentence is positive.\n");
    } else if (sentimentScore < 0) {
        printf("The sentiment of the sentence is negative.\n");
    } else {
        printf("The sentiment of the sentence is neutral.\n");
    }

    return 0;
}