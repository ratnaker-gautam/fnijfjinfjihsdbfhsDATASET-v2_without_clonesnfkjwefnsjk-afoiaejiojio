//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <math.h>

#define MAX_SENTIMENT_VALUE 100
#define MAX_SENTENCE_LENGTH 1000
#define MAX_WORD_LENGTH 50

// Function to calculate the sentiment score for a given sentence
int calculateSentimentScore(char *sentence) {
    int score = 0;
    int i = 0;
    while (sentence[i]!= '\0') {
        if (isalpha(sentence[i])) {
            if (isupper(sentence[i])) {
                score += 1;
            } else {
                score -= 1;
            }
        }
        i++;
    }
    return score;
}

// Function to tokenize a given sentence
int tokenizeSentence(char *sentence, char *tokens[]) {
    int i = 0;
    int j = 0;
    char *token;
    token = strtok(sentence, " ");
    while (token!= NULL) {
        tokens[j] = token;
        j++;
        token = strtok(NULL, " ");
    }
    return j;
}

// Function to perform sentiment analysis on a given text file
void sentimentAnalysis(FILE *file) {
    char sentence[MAX_SENTENCE_LENGTH];
    char tokens[MAX_SENTENCE_LENGTH][MAX_WORD_LENGTH];
    int numTokens;
    int totalSentimentScore = 0;
    int sentenceCount = 0;

    while (fgets(sentence, MAX_SENTENCE_LENGTH, file)!= NULL) {
        sentenceCount++;
        numTokens = tokenizeSentence(sentence, tokens);
        for (int i = 0; i < numTokens; i++) {
            totalSentimentScore += calculateSentimentScore(tokens[i]);
        }
    }

    double averageSentimentScore = (double) totalSentimentScore / sentenceCount;
    printf("Average sentiment score: %.2f\n", averageSentimentScore);
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage:./sentiment_analysis <filename>\n");
        return 1;
    }

    FILE *file;
    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    sentimentAnalysis(file);

    fclose(file);
    return 0;
}