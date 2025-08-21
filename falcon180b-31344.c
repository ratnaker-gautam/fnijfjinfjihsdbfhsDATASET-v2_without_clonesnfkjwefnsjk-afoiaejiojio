//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCE_LENGTH 1000
#define NUM_SENTIMENTS 6

typedef struct {
    char *name;
    double weight;
} Sentiment;

Sentiment sentiments[NUM_SENTIMENTS] = {{"happy", 1.0},
                                        {"sad", -1.0},
                                        {"angry", -1.0},
                                        {"excited", 1.0},
                                        {"bored", -1.0},
                                        {"calm", 1.0}};

double analyzeSentence(char *sentence) {
    double sentimentScore = 0.0;
    int i;

    for (i = 0; i < NUM_SENTIMENTS; i++) {
        Sentiment *currentSentiment = &sentiments[i];
        char *word = strtok(sentence, " ");
        while (word!= NULL) {
            if (strcmp(word, currentSentiment->name) == 0) {
                sentimentScore += currentSentiment->weight;
            }
            word = strtok(NULL, " ");
        }
    }

    return sentimentScore;
}

int main() {
    char input[MAX_SENTENCE_LENGTH];

    printf("Enter a sentence: ");
    fgets(input, MAX_SENTENCE_LENGTH, stdin);

    double sentimentScore = analyzeSentence(input);

    if (sentimentScore > 0) {
        printf("The sentence expresses a positive sentiment.\n");
    } else if (sentimentScore < 0) {
        printf("The sentence expresses a negative sentiment.\n");
    } else {
        printf("The sentence is neutral.\n");
    }

    return 0;
}