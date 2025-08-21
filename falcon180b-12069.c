//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define NUM_SENTIMENTS 6

typedef struct {
    char *word;
    int score;
} SentimentWord;

SentimentWord positiveWords[] = {{"happy", 4}, {"love", 3}, {"great", 2}, {"good", 2}, {"awesome", 2}, {"excellent", 2}, {"fantastic", 2}, {"amazing", 2}, {"wonderful", 2}, {"terrific", 2}};
SentimentWord negativeWords[] = {{"hate", -4}, {"sad", -3}, {"bad", -2}, {"poor", -2}, {"terrible", -3}, {"awful", -3}, {"horrible", -3}, {"disappointing", -2}, {"unhappy", -2}, {"upset", -2}};

int getSentimentScore(char *sentence) {
    int score = 0;
    int i;
    char *token;
    char *copy = strdup(sentence);
    token = strtok(copy, " ");
    while (token!= NULL) {
        for (i = 0; i < NUM_SENTIMENTS; i++) {
            if (strcmp(token, positiveWords[i].word) == 0) {
                score += positiveWords[i].score;
                break;
            } else if (strcmp(token, negativeWords[i].word) == 0) {
                score -= negativeWords[i].score;
                break;
            }
        }
        token = strtok(NULL, " ");
    }
    free(copy);
    return score;
}

int main() {
    FILE *inputFile;
    char sentence[MAX_SENTENCE_LENGTH];
    int sentenceCount = 0;
    int totalScore = 0;

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    while (fgets(sentence, MAX_SENTENCE_LENGTH, inputFile)!= NULL) {
        sentenceCount++;
        totalScore += getSentimentScore(sentence);
    }

    printf("Total number of sentences: %d\n", sentenceCount);
    printf("Total sentiment score: %d\n", totalScore);

    fclose(inputFile);
    return 0;
}