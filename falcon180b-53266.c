//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 100
#define NUM_SENTIMENTS 3

struct Sentiment {
    char *name;
    int value;
};

struct Sentiment sentiments[NUM_SENTIMENTS] = {
    {"Positive", 1},
    {"Negative", -1},
    {"Neutral", 0}
};

void analyzeSentence(char *sentence) {
    int i, j, k, sentimentIndex, maxIndex = 0, maxValue = 0;
    char *token;

    for (i = 0; i < NUM_SENTIMENTS; i++) {
        sentiments[i].value = 0;
    }

    token = strtok(sentence, " ");
    while (token!= NULL) {
        for (j = 0; j < NUM_SENTIMENTS; j++) {
            if (strcmp(token, sentiments[j].name) == 0) {
                sentiments[j].value++;
                break;
            }
        }

        if (j == NUM_SENTIMENTS) {
            for (k = 0; k < NUM_SENTIMENTS; k++) {
                if (sentiments[k].value > maxValue) {
                    maxIndex = k;
                    maxValue = sentiments[k].value;
                }
            }
        }

        token = strtok(NULL, " ");
    }

    for (i = 0; i < NUM_SENTIMENTS; i++) {
        if (i == maxIndex) {
            printf("%s: %d\n", sentiments[i].name, sentiments[i].value);
        } else {
            printf("%s: %d\n", sentiments[i].name, sentiments[i].value);
        }
    }
}

int main() {
    char input[MAX_SENTENCE_LENGTH];

    printf("Enter a sentence: ");
    fgets(input, MAX_SENTENCE_LENGTH, stdin);

    analyzeSentence(input);

    return 0;
}