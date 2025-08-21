//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_SENTENCE_LENGTH 1000
#define NUM_SENTIMENTS 6

typedef struct {
    char *name;
    int score;
} Sentiment;

Sentiment sentiments[NUM_SENTIMENTS] = {
    {"joy", 0},
    {"sadness", 0},
    {"anger", 0},
    {"fear", 0},
    {"disgust", 0},
    {"surprise", 0}
};

void initializeSentiments() {
    for (int i = 0; i < NUM_SENTIMENTS; i++) {
        sentiments[i].score = 0;
    }
}

void analyzeSentiment(char *sentence) {
    int length = strlen(sentence);
    if (length > MAX_SENTENCE_LENGTH) {
        length = MAX_SENTENCE_LENGTH;
    }

    char *tokens[length];
    int numTokens = 0;
    char *token = strtok(sentence, " ");
    while (token!= NULL) {
        tokens[numTokens++] = token;
        token = strtok(NULL, " ");
    }

    for (int i = 0; i < numTokens; i++) {
        char *token = tokens[i];
        int tokenLength = strlen(token);
        for (int j = 0; j < tokenLength; j++) {
            if (isalpha(token[j])) {
                token[j] = tolower(token[j]);
            }
        }

        for (int k = 0; k < NUM_SENTIMENTS; k++) {
            if (strstr(token, sentiments[k].name)!= NULL) {
                sentiments[k].score++;
                break;
            }
        }
    }
}

void printSentiments() {
    for (int i = 0; i < NUM_SENTIMENTS; i++) {
        printf("%s: %d\n", sentiments[i].name, sentiments[i].score);
    }
}

int main() {
    initializeSentiments();

    char sentence[MAX_SENTENCE_LENGTH];
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    analyzeSentiment(sentence);

    printSentiments();

    return 0;
}