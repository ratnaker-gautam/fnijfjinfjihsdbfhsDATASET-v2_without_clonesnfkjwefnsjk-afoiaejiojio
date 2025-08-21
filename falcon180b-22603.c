//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCE_LENGTH 1000
#define NUM_SENTIMENTS 6

typedef struct {
    char *name;
    int value;
} Sentiment;

Sentiment sentiments[NUM_SENTIMENTS] = {
    {"Love", 5},
    {"Happiness", 4},
    {"Excitement", 3},
    {"Sadness", -2},
    {"Anger", -4},
    {"Disgust", -5}
};

int analyze_sentence(char *sentence) {
    int length = strlen(sentence);
    if (length > MAX_SENTENCE_LENGTH) {
        printf("Sentence is too long.\n");
        return -1;
    }

    int score = 0;
    bool found_sentiment = false;

    char *token = strtok(sentence, " ");
    while (token!= NULL) {
        for (int i = 0; i < NUM_SENTIMENTS; i++) {
            if (strcmp(token, sentiments[i].name) == 0) {
                score += sentiments[i].value;
                found_sentiment = true;
                break;
            }
        }

        if (!found_sentiment && isalnum(token[0])) {
            score += 1;
        } else if (!found_sentiment) {
            score -= 1;
        }

        token = strtok(NULL, " ");
    }

    return score;
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];

    printf("Enter a sentence:\n");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    int score = analyze_sentence(sentence);

    if (score == -1) {
        return 1;
    }

    printf("Sentiment score: %d\n", score);

    for (int i = 0; i < NUM_SENTIMENTS; i++) {
        if (score == sentiments[i].value) {
            printf("The sentiment of the sentence is %s.\n", sentiments[i].name);
            return 0;
        }
    }

    printf("The sentiment of the sentence could not be determined.\n");
    return 0;
}