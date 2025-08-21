//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: thoughtful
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
    {"very negative", -4},
    {"negative", -2},
    {"neutral", 0},
    {"positive", 2},
    {"very positive", 4}
};

int get_sentiment_value(char *sentiment_name) {
    int i;
    for (i = 0; i < NUM_SENTIMENTS; i++) {
        if (strcmp(sentiment_name, sentiments[i].name) == 0) {
            return sentiments[i].value;
        }
    }
    return -1;
}

int analyze_sentiment(char *sentence) {
    int i, j, k, sentiment_value, max_value = 0, max_index = 0;
    char *word;

    for (i = 0; i < NUM_SENTIMENTS; i++) {
        sentiment_value = get_sentiment_value(sentiments[i].name);
        if (sentiment_value == -1) {
            printf("Invalid sentiment: %s\n", sentiments[i].name);
            exit(1);
        }
    }

    word = strtok(sentence, " ");
    while (word!= NULL) {
        for (j = 0; j < NUM_SENTIMENTS; j++) {
            k = 0;
            while (sentiments[j].name[k]!= '\0' && isalpha(sentiments[j].name[k])) {
                if (tolower(sentiments[j].name[k]) == tolower(word[0])) {
                    break;
                }
                k++;
            }
            if (k == strlen(sentiments[j].name)) {
                max_value = sentiments[j].value;
                max_index = j;
                break;
            }
        }
        word = strtok(NULL, " ");
    }

    return max_index;
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];

    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    int sentiment_index = analyze_sentiment(sentence);

    printf("Sentiment: %s (%d)\n", sentiments[sentiment_index].name, sentiments[sentiment_index].value);

    return 0;
}