//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: futuristic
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
    {"joy", 1},
    {"sadness", -1},
    {"anger", -1},
    {"fear", -1},
    {"disgust", -1},
    {"surprise", 1}
};

int get_sentiment_index(char *sentiment_name) {
    for (int i = 0; i < NUM_SENTIMENTS; i++) {
        if (strcmp(sentiments[i].name, sentiment_name) == 0) {
            return i;
        }
    }
    return -1;
}

int analyze_sentence(char *sentence) {
    int total_sentiment = 0;
    char *token;
    token = strtok(sentence, " ");
    while (token!= NULL) {
        int sentiment_index = get_sentiment_index(token);
        if (sentiment_index!= -1) {
            total_sentiment += sentiments[sentiment_index].value;
        }
        token = strtok(NULL, " ");
    }
    return total_sentiment;
}

int main() {
    char input_text[MAX_SENTENCE_LENGTH];
    printf("Enter a sentence: ");
    fgets(input_text, MAX_SENTENCE_LENGTH, stdin);
    input_text[strcspn(input_text, "\n")] = '\0';

    int sentiment_score = analyze_sentence(input_text);

    if (sentiment_score > 0) {
        printf("The sentence expresses a positive sentiment.\n");
    } else if (sentiment_score < 0) {
        printf("The sentence expresses a negative sentiment.\n");
    } else {
        printf("The sentence is neutral.\n");
    }

    return 0;
}