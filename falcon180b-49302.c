//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_SENTENCE_LENGTH 1000
#define NUM_SENTIMENTS 6

typedef struct {
    char *sentiment;
    int score;
} Sentiment;

Sentiment sentiments[] = {
    {"happy", 1},
    {"sad", -1},
    {"angry", -1},
    {"excited", 1},
    {"bored", -1},
    {"confused", 0}
};

double get_sentiment_score(char *sentence) {
    int i, j, k, l;
    int total_words = 0;
    int positive_words = 0;
    int negative_words = 0;
    int sentiment_index = -1;
    double score = 0;

    for (i = 0; i < NUM_SENTIMENTS; i++) {
        if (strcmp(sentiments[i].sentiment, "happy") == 0) {
            sentiment_index = i;
            break;
        }
    }

    char *token = strtok(sentence, " ");
    while (token!= NULL) {
        total_words++;

        for (j = 0; j < NUM_SENTIMENTS; j++) {
            if (strcmp(sentiments[j].sentiment, "happy") == 0) {
                for (k = 0; k < strlen(token); k++) {
                    if (isalpha(token[k])) {
                        token[k] = tolower(token[k]);
                    }
                }
                if (strcmp(token, "happy") == 0) {
                    positive_words++;
                }
            }
        }

        token = strtok(NULL, " ");
    }

    if (positive_words > 0) {
        score = (double) positive_words / total_words;
    } else {
        score = -1;
    }

    return score;
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    double sentiment_score = get_sentiment_score(sentence);

    if (sentiment_score > 0) {
        printf("The sentiment of the sentence is positive.\n");
    } else if (sentiment_score < 0) {
        printf("The sentiment of the sentence is negative.\n");
    } else {
        printf("The sentiment of the sentence is neutral.\n");
    }

    return 0;
}