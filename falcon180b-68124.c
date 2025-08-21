//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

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
    {"surprise", 1},
    {"disgust", -1}
};

int get_sentiment_value(char *sentiment_name) {
    int i;

    for (i = 0; i < NUM_SENTIMENTS; i++) {
        if (strcmp(sentiment_name, sentiments[i].name) == 0) {
            return sentiments[i].value;
        }
    }

    return 0;
}

int analyze_sentiment(char *sentence) {
    int length = strlen(sentence);
    int i;
    int total_value = 0;

    for (i = 0; i < length; i++) {
        if (isalpha(sentence[i])) {
            char word[MAX_SENTENCE_LENGTH];
            int j;

            for (j = i; isalpha(sentence[j]); j++) {
                word[j - i] = tolower(sentence[j]);
            }

            word[j - i] = '\0';

            int sentiment_value = get_sentiment_value(word);

            if (sentiment_value!= 0) {
                total_value += sentiment_value;
            }
        }
    }

    return total_value;
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];

    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    int sentiment_value = analyze_sentiment(sentence);

    if (sentiment_value > 0) {
        printf("The sentence expresses a positive sentiment.\n");
    } else if (sentiment_value < 0) {
        printf("The sentence expresses a negative sentiment.\n");
    } else {
        printf("The sentence is neutral.\n");
    }

    return 0;
}