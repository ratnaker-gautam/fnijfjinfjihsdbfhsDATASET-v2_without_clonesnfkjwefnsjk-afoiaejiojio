//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_WORD_LENGTH 10
#define NUM_SENTIMENTS 3

typedef struct {
    char *word;
    int sentiment;
} WordSentiment;

WordSentiment sentiments[NUM_SENTIMENTS] = {{"happy", 1}, {"sad", -1}, {"angry", -1}};

int getSentiment(char *sentence) {
    int sentiment = 0;
    char *token = strtok(sentence, " ");
    while (token!= NULL) {
        int i;
        for (i = 0; i < NUM_SENTIMENTS; i++) {
            if (strcmp(token, sentiments[i].word) == 0) {
                sentiment += sentiments[i].sentiment;
                break;
            }
        }
        token = strtok(NULL, " ");
    }
    return sentiment;
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);
    int length = strlen(sentence);
    if (length > MAX_SENTENCE_LENGTH) {
        printf("Sentence is too long.\n");
        return 1;
    }
    int i;
    for (i = 0; i < length; i++) {
        if (!isalpha(sentence[i])) {
            printf("Invalid character in sentence.\n");
            return 1;
        }
    }
    int sentiment = getSentiment(sentence);
    if (sentiment == 0) {
        printf("Neutral sentiment.\n");
    } else if (sentiment > 0) {
        printf("Positive sentiment.\n");
    } else {
        printf("Negative sentiment.\n");
    }
    return 0;
}