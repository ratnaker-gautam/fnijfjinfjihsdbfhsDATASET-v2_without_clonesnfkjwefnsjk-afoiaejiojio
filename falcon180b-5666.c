//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCE_LENGTH 100
#define NUM_SENTIMENTS 3

// Function to remove punctuations from a string
void removePunctuations(char* sentence) {
    int i = 0;
    int j = 0;
    while (*sentence) {
        if (!isalnum(*sentence)) {
            i++;
        } else {
            sentence[j++] = tolower(*sentence);
        }
        sentence++;
    }
    sentence[j] = '\0';
}

// Function to split a string into words
void splitWords(char* sentence, char words[MAX_SENTENCE_LENGTH][20]) {
    int i = 0;
    char* token = strtok(sentence, " ");
    while (token!= NULL) {
        strcpy(words[i], token);
        i++;
        token = strtok(NULL, " ");
    }
}

// Function to calculate the sentiment score of a sentence
int calculateSentimentScore(char words[MAX_SENTENCE_LENGTH][20]) {
    int positiveWordsCount = 0;
    int negativeWordsCount = 0;
    int neutralWordsCount = 0;

    for (int i = 0; i < MAX_SENTENCE_LENGTH; i++) {
        if (strcmp(words[i], "happy") == 0 || strcmp(words[i], "joy") == 0 || strcmp(words[i], "love") == 0) {
            positiveWordsCount++;
        } else if (strcmp(words[i], "sad") == 0 || strcmp(words[i], "hate") == 0 || strcmp(words[i], "angry") == 0) {
            negativeWordsCount++;
        } else {
            neutralWordsCount++;
        }
    }

    int sentimentScore = (positiveWordsCount - negativeWordsCount);

    if (sentimentScore > 0) {
        return 1; // Positive sentiment
    } else if (sentimentScore < 0) {
        return -1; // Negative sentiment
    } else {
        return 0; // Neutral sentiment
    }
}

// Function to print the sentiment analysis result
void printSentimentAnalysisResult(int sentimentScore) {
    if (sentimentScore > 0) {
        printf("Positive sentiment\n");
    } else if (sentimentScore < 0) {
        printf("Negative sentiment\n");
    } else {
        printf("Neutral sentiment\n");
    }
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    removePunctuations(sentence);

    char words[MAX_SENTENCE_LENGTH][20];
    splitWords(sentence, words);

    int sentimentScore = calculateSentimentScore(words);

    printSentimentAnalysisResult(sentimentScore);

    return 0;
}