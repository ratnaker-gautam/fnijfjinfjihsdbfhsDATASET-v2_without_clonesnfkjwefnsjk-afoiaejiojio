//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: peaceful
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
    {"anger", -1},
    {"disgust", -1},
    {"fear", -1},
    {"happiness", 1},
    {"sadness", -1},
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

int analyze_sentence(char *sentence) {
    int length = strlen(sentence);
    if (length > MAX_SENTENCE_LENGTH) {
        return -1;
    }

    int sentiment_score = 0;
    int num_positive_words = 0;
    int num_negative_words = 0;

    char *token = strtok(sentence, " ");
    while (token!= NULL) {
        int sentiment_index = get_sentiment_index(token);
        if (sentiment_index >= 0) {
            sentiment_score += sentiments[sentiment_index].value;
            if (sentiments[sentiment_index].value > 0) {
                num_positive_words++;
            } else {
                num_negative_words++;
            }
        }
        token = strtok(NULL, " ");
    }

    if (num_positive_words > num_negative_words) {
        sentiment_score += 1;
    } else if (num_negative_words > num_positive_words) {
        sentiment_score -= 1;
    }

    return sentiment_score;
}

int main() {
    char input_sentence[MAX_SENTENCE_LENGTH];

    printf("Enter a sentence to analyze: ");
    fgets(input_sentence, MAX_SENTENCE_LENGTH, stdin);
    input_sentence[strcspn(input_sentence, "\n")] = '\0';

    int sentiment_score = analyze_sentence(input_sentence);

    if (sentiment_score == -1) {
        printf("Sentence is too long.\n");
    } else {
        printf("Sentiment score: %d\n", sentiment_score);
    }

    return 0;
}