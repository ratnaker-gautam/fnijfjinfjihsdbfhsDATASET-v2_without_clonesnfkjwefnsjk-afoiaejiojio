//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000

// Function to remove punctuation from a sentence
void removePunctuation(char* sentence) {
    int i, j;
    for (i = 0, j = 0; sentence[i]!= '\0'; i++) {
        if (!isspace(sentence[i]) &&!ispunct(sentence[i])) {
            sentence[j++] = tolower(sentence[i]);
        }
    }
    sentence[j] = '\0';
}

// Function to tokenize a sentence into words
int tokenizeSentence(char* sentence, char** tokens) {
    int numTokens = 0;
    char* token = strtok(sentence, " ");
    while (token!= NULL) {
        tokens[numTokens++] = token;
        token = strtok(NULL, " ");
    }
    return numTokens;
}

// Function to calculate the sentiment score of a sentence
int calculateSentimentScore(char** tokens, int numTokens) {
    int positiveWords = 0, negativeWords = 0;
    for (int i = 0; i < numTokens; i++) {
        if (strcmp(tokens[i], "happy") == 0 || strcmp(tokens[i], "joy") == 0 ||
            strcmp(tokens[i], "love") == 0 || strcmp(tokens[i], "like") == 0) {
            positiveWords++;
        } else if (strcmp(tokens[i], "sad") == 0 || strcmp(tokens[i], "hate") == 0 ||
                    strcmp(tokens[i], "dislike") == 0 || strcmp(tokens[i], "angry") == 0) {
            negativeWords++;
        }
    }
    return positiveWords - negativeWords;
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    // Remove punctuation and convert to lowercase
    removePunctuation(sentence);

    // Tokenize the sentence into words
    char* tokens[100];
    int numTokens = tokenizeSentence(sentence, tokens);

    // Calculate the sentiment score
    int sentimentScore = calculateSentimentScore(tokens, numTokens);

    // Print the result
    if (sentimentScore > 0) {
        printf("The sentiment of the sentence is positive.\n");
    } else if (sentimentScore < 0) {
        printf("The sentiment of the sentence is negative.\n");
    } else {
        printf("The sentiment of the sentence is neutral.\n");
    }

    return 0;
}