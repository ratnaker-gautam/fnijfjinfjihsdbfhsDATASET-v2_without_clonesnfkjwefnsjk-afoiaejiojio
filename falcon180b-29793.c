//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCE_LENGTH 1000
#define NUM_SENTIMENTS 3

typedef struct {
    char *name;
    int score;
} Sentiment;

Sentiment sentiments[NUM_SENTIMENTS] = {{"Positive", 1}, {"Negative", -1}, {"Neutral", 0}};

int is_sentence_positive(char *sentence) {
    int i;
    int total_score = 0;

    for (i = 0; i < NUM_SENTIMENTS; i++) {
        int sentence_score = 0;
        char *word;
        char *token;

        word = strtok(sentence, " ");
        while (word!= NULL) {
            token = strtok(word, ",");
            while (token!= NULL) {
                if (strcmp(token, sentiments[i].name) == 0) {
                    sentence_score++;
                }
                token = strtok(NULL, ",");
            }
            word = strtok(NULL, " ");
        }

        total_score += sentence_score * sentiments[i].score;
    }

    return total_score;
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];

    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    int score = is_sentence_positive(sentence);

    if (score > 0) {
        printf("The sentence is positive.\n");
    } else if (score < 0) {
        printf("The sentence is negative.\n");
    } else {
        printf("The sentence is neutral.\n");
    }

    return 0;
}