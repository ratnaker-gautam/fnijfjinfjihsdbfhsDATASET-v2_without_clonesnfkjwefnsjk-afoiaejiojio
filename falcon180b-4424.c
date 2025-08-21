//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_WORD_LENGTH 50

// Function to remove punctuation and convert to lowercase
void preprocess(char* sentence) {
    int i, j;
    for (i = 0, j = 0; sentence[i]!= '\0'; i++) {
        if (!isspace(sentence[i]) &&!ispunct(sentence[i])) {
            sentence[j++] = tolower(sentence[i]);
        }
    }
    sentence[j] = '\0';
}

// Function to split sentence into words
void split(char* sentence, char* words[]) {
    int i, j;
    for (i = 0, j = 0; sentence[i]!= '\0'; i++) {
        if (isspace(sentence[i])) {
            words[j++] = sentence + i;
            while (isspace(sentence[i])) {
                i++;
            }
        }
    }
    words[j] = NULL;
}

// Function to calculate sentiment score
int calculateSentiment(char* words[], int numWords) {
    int i;
    int positive = 0;
    int negative = 0;
    for (i = 0; i < numWords; i++) {
        if (strcmp(words[i], "happy") == 0 || strcmp(words[i], "joy") == 0) {
            positive++;
        } else if (strcmp(words[i], "sad") == 0 || strcmp(words[i], "angry") == 0) {
            negative++;
        }
    }
    return positive - negative;
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    char words[MAX_WORD_LENGTH][MAX_WORD_LENGTH];
    int numWords;
    int sentimentScore;

    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    // Remove punctuation and convert to lowercase
    preprocess(sentence);

    // Split sentence into words
    split(sentence, words);
    numWords = 0;
    while (words[numWords]!= NULL) {
        numWords++;
    }

    // Calculate sentiment score
    sentimentScore = calculateSentiment(words, numWords);

    if (sentimentScore > 0) {
        printf("The sentiment of the sentence is positive.\n");
    } else if (sentimentScore < 0) {
        printf("The sentiment of the sentence is negative.\n");
    } else {
        printf("The sentiment of the sentence is neutral.\n");
    }

    return 0;
}