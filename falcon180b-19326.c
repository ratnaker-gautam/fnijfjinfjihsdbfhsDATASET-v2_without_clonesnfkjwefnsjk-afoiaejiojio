//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_SENTENCE_LENGTH 1000
#define NUM_SENTIMENTS 6

typedef struct {
    char *name;
    int value;
} Sentiment;

Sentiment sentiments[NUM_SENTIMENTS] = {
    {"joy", 1},
    {"sadness", -1},
    {"anger", -1},
    {"fear", -1},
    {"disgust", -1},
    {"surprise", 1}
};

int get_sentiment_index(char *sentiment_name) {
    int i;
    for (i = 0; i < NUM_SENTIMENTS; i++) {
        if (strcmp(sentiment_name, sentiments[i].name) == 0) {
            return i;
        }
    }
    return -1;
}

int analyze_sentiment(char *sentence) {
    int length = strlen(sentence);
    if (length > MAX_SENTENCE_LENGTH) {
        return 0;
    }

    int sentiment_index = 0;
    int total_sentiment = 0;

    char *word = strtok(sentence, " ");
    while (word!= NULL) {
        int word_sentiment_index = get_sentiment_index(word);
        if (word_sentiment_index!= -1) {
            total_sentiment += sentiments[word_sentiment_index].value;
        }
        word = strtok(NULL, " ");
    }

    return total_sentiment;
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];

    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    int sentiment = analyze_sentiment(sentence);

    if (sentiment == 0) {
        printf("Sentence is too long.\n");
    } else {
        printf("Sentiment score: %d\n", sentiment);
    }

    return 0;
}