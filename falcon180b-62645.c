//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_SENTENCES 1000
#define MAX_WORDS 1000
#define MAX_CHARS 1000

typedef struct {
    char *word;
    int count;
} WordFrequency;

typedef struct {
    int numSentences;
    int numWords;
    int numChars;
    float avgSentenceLength;
    WordFrequency *wordFrequencies;
} SentimentStats;

SentimentStats analyze(char *text) {
    SentimentStats stats = {0};
    stats.wordFrequencies = (WordFrequency *)malloc(MAX_WORDS * sizeof(WordFrequency));
    memset(stats.wordFrequencies, 0, MAX_WORDS * sizeof(WordFrequency));

    char *sentence = strtok(text, ".");
    int numSentences = 0;
    while (sentence!= NULL) {
        numSentences++;
        sentence = strtok(NULL, ".");
    }
    stats.numSentences = numSentences;

    char *token = strtok(text, " ");
    int numWords = 0;
    while (token!= NULL) {
        numWords++;
        token = strtok(NULL, " ");
    }
    stats.numWords = numWords;

    int numChars = strlen(text);
    stats.numChars = numChars;

    stats.avgSentenceLength = (float)numChars / numSentences;

    char *word = strtok(text, " ");
    while (word!= NULL) {
        WordFrequency *freq = stats.wordFrequencies;
        while (freq->word!= NULL && strcmp(word, freq->word)!= 0) {
            freq++;
        }
        if (freq->word == NULL) {
            freq->word = strdup(word);
            freq->count = 1;
        } else {
            freq->count++;
        }
        word = strtok(NULL, " ");
    }

    return stats;
}

void printStats(SentimentStats stats) {
    printf("Number of sentences: %d\n", stats.numSentences);
    printf("Number of words: %d\n", stats.numWords);
    printf("Number of characters: %d\n", stats.numChars);
    printf("Average sentence length: %.2f\n", stats.avgSentenceLength);

    printf("\nWord frequencies:\n");
    WordFrequency *freq = stats.wordFrequencies;
    while (freq->word!= NULL) {
        printf("%s: %d\n", freq->word, freq->count);
        freq++;
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <text>\n", argv[0]);
        return 1;
    }

    char *text = argv[1];
    SentimentStats stats = analyze(text);
    printStats(stats);

    return 0;
}