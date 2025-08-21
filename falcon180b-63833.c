//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <math.h>

#define MAX_SENTENCE_LENGTH 1000
#define NUM_SENTIMENTS 6

typedef struct {
    char *name;
    int value;
} Sentiment;

Sentiment sentiments[NUM_SENTIMENTS] = {
    {"Joy", 1},
    {"Sadness", -1},
    {"Anger", -1},
    {"Fear", -1},
    {"Surprise", 1},
    {"Disgust", -1}
};

int get_sentiment_index(char *sentiment_name) {
    for (int i = 0; i < NUM_SENTIMENTS; i++) {
        if (strcmp(sentiment_name, sentiments[i].name) == 0) {
            return i;
        }
    }
    return -1;
}

void analyze_sentiment(char *text) {
    int num_words = 0;
    int num_positive_words = 0;
    int num_negative_words = 0;

    char *word = strtok(text, " ");
    while (word!= NULL) {
        num_words++;

        int sentiment_index = get_sentiment_index(word);
        if (sentiment_index >= 0) {
            if (sentiments[sentiment_index].value > 0) {
                num_positive_words++;
            } else {
                num_negative_words++;
            }
        }

        word = strtok(NULL, " ");
    }

    double positivity = (double)num_positive_words / num_words;
    double negativity = (double)num_negative_words / num_words;

    printf("Positivity: %.2f%%\n", positivity * 100);
    printf("Negativity: %.2f%%\n", negativity * 100);
}

int main() {
    char text[MAX_SENTENCE_LENGTH];

    printf("Enter a sentence: ");
    fgets(text, MAX_SENTENCE_LENGTH, stdin);

    analyze_sentiment(text);

    return 0;
}