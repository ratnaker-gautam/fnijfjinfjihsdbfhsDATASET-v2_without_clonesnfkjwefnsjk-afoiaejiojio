//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50
#define NUM_SENTIMENTS 3

typedef struct {
    char word[MAX_WORD_LENGTH];
    int sentiment;
} WordSentiment;

typedef struct {
    WordSentiment words[MAX_WORDS];
    int numWords;
} Sentiment;

Sentiment analyzeSentiment(char* sentence) {
    Sentiment result = { 0 };
    char* word = strtok(sentence, " ");
    while (word!= NULL) {
        WordSentiment ws = { 0 };
        strncpy(ws.word, word, MAX_WORD_LENGTH);
        ws.word[MAX_WORD_LENGTH - 1] = '\0';
        if (isalpha(ws.word[0])) {
            ws.sentiment = 1; // Positive
        } else if (isalpha(ws.word[0])) {
            ws.sentiment = -1; // Negative
        } else {
            ws.sentiment = 0; // Neutral
        }
        result.words[result.numWords++] = ws;
        word = strtok(NULL, " ");
    }
    return result;
}

void printSentiment(Sentiment sentiment) {
    printf("Sentiment analysis:\n");
    printf("---------------------\n");
    for (int i = 0; i < sentiment.numWords; i++) {
        printf("%s - %d\n", sentiment.words[i].word, sentiment.words[i].sentiment);
    }
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    printf("Enter a sentence to analyze:\n");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);
    Sentiment sentiment = analyzeSentiment(sentence);
    printSentiment(sentiment);
    return 0;
}