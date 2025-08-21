//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define NUM_SENTIMENTS 3

typedef struct {
    char *sentiment;
    int count;
} Sentiment;

Sentiment sentiments[NUM_SENTIMENTS] = {{"Happy", 0}, {"Sad", 0}, {"Neutral", 0}};

void analyze_sentiment(char *sentence) {
    int i;
    int length = strlen(sentence);
    char *token;
    int num_tokens = 0;

    // Tokenize the sentence
    token = strtok(sentence, " ");
    while (token!= NULL) {
        num_tokens++;
        token = strtok(NULL, " ");
    }

    // Analyze the sentiment based on the number of tokens
    if (num_tokens > 10) {
        for (i = 0; i < NUM_SENTIMENTS; i++) {
            if (strcmp(sentiments[i].sentiment, "Happy") == 0) {
                sentiments[i].count++;
            }
        }
    } else if (num_tokens < 5) {
        for (i = 0; i < NUM_SENTIMENTS; i++) {
            if (strcmp(sentiments[i].sentiment, "Sad") == 0) {
                sentiments[i].count++;
            }
        }
    } else {
        for (i = 0; i < NUM_SENTIMENTS; i++) {
            if (strcmp(sentiments[i].sentiment, "Neutral") == 0) {
                sentiments[i].count++;
            }
        }
    }
}

void print_sentiments() {
    int i;
    for (i = 0; i < NUM_SENTIMENTS; i++) {
        printf("%s: %d\n", sentiments[i].sentiment, sentiments[i].count);
    }
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    int num_sentences = 0;
    while (fgets(sentence, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        num_sentences++;
        analyze_sentiment(sentence);
    }
    print_sentiments();
    return 0;
}