//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: Alan Turing
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>

#define MAX_SENTENCE_LENGTH 1000
#define NUM_SENTIMENTS 6

typedef struct {
    char *name;
    double weight;
} Sentiment;

Sentiment sentiments[NUM_SENTIMENTS] = {
    {"happy", 0.5},
    {"sad", -0.5},
    {"angry", -0.7},
    {"excited", 0.7},
    {"bored", -0.3},
    {"confused", -0.2}
};

double get_sentiment_score(char *sentence, Sentiment sentiment) {
    int i, j;
    int sentence_length = strlen(sentence);
    double score = 0;

    for (i = 0; i < sentence_length; i++) {
        if (isalpha(sentence[i])) {
            for (j = 0; j < NUM_SENTIMENTS; j++) {
                if (strcmp(sentiment.name, sentiments[j].name) == 0) {
                    score += pow(10, (double)sentence_length - i - 1);
                }
            }
        }
    }

    return score;
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];

    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    int max_index = 0;
    double max_score = -1000;

    for (int i = 0; i < NUM_SENTIMENTS; i++) {
        double score = get_sentiment_score(sentence, sentiments[i]);

        if (score > max_score) {
            max_score = score;
            max_index = i;
        }
    }

    printf("The dominant sentiment in the sentence is: %s (score: %.2f)\n", sentiments[max_index].name, max_score);

    return 0;
}