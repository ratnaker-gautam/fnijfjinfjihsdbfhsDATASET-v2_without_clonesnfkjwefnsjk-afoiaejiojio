//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: secure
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

Sentiment sentiments[NUM_SENTIMENTS] = {{"Very Negative", -3}, {"Negative", -2}, {"Neutral", 0}, {"Positive", 2}, {"Very Positive", 3}};

int get_sentiment_index(char *sentence) {
    int i;
    int max_score = 0;
    int index = 0;

    for (i = 0; i < NUM_SENTIMENTS; i++) {
        int score = 0;
        char *keyword = sentiments[i].name;

        while (*keyword!= '\0') {
            if (strstr(sentence, keyword)!= NULL) {
                score++;
            }
            keyword++;
        }

        if (score > max_score) {
            max_score = score;
            index = i;
        }
    }

    return index;
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    int sentiment_index;

    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    sentence[strcspn(sentence, "\n")] = '\0';

    sentiment_index = get_sentiment_index(sentence);

    printf("The sentiment of the sentence is: %s (%d)\n", sentiments[sentiment_index].name, sentiments[sentiment_index].value);

    return 0;
}