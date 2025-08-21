//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_WORD_LENGTH 20
#define NUM_SENTIMENTS 3

typedef struct {
    char *word;
    int sentiment;
} SentimentWord;

SentimentWord sentimentWords[NUM_SENTIMENTS] = {
    {"happy", 1},
    {"sad", -1},
    {"angry", -1}
};

int getSentiment(char *sentence) {
    int sentiment = 0;
    char *word = strtok(sentence, " ");

    while (word!= NULL) {
        int i;
        for (i = 0; i < NUM_SENTIMENTS; i++) {
            if (strcmp(word, sentimentWords[i].word) == 0) {
                sentiment += sentimentWords[i].sentiment;
                break;
            }
        }
        word = strtok(NULL, " ");
    }

    return sentiment;
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    FILE *fp;

    fp = fopen("input.txt", "r");

    if (fp == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(sentence, MAX_SENTENCE_LENGTH, fp)!= NULL) {
        int sentiment = getSentiment(sentence);
        printf("Sentiment: %d\n", sentiment);
    }

    fclose(fp);

    return 0;
}