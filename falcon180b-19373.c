//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_WORD_LENGTH 50
#define NUM_SENTIMENTS 5

typedef struct {
    char *sentiment;
    int score;
} Sentiment;

Sentiment sentiments[NUM_SENTIMENTS] = {
    {"happy", 0},
    {"sad", 0},
    {"angry", 0},
    {"surprised", 0},
    {"neutral", 0}
};

void process_sentence(char *sentence) {
    int i, j, k, word_length;
    char *word;
    bool found_sentiment = false;

    for (i = 0; i < NUM_SENTIMENTS; i++) {
        sentiments[i].score = 0;
    }

    for (i = 0; i < strlen(sentence); i++) {
        if (isspace(sentence[i])) {
            word = malloc(MAX_WORD_LENGTH * sizeof(char));
            k = 0;
            while (i < strlen(sentence) &&!isspace(sentence[i])) {
                word[k] = tolower(sentence[i]);
                i++;
                k++;
            }
            word[k] = '\0';
            word_length = strlen(word);

            for (j = 0; j < NUM_SENTIMENTS; j++) {
                if (strstr(word, sentiments[j].sentiment)) {
                    sentiments[j].score += word_length;
                    found_sentiment = true;
                    break;
                }
            }

            free(word);
        }
    }

    if (!found_sentiment) {
        for (i = 0; i < NUM_SENTIMENTS; i++) {
            if (sentiments[i].score > 0) {
                sentiments[i].score = 0;
            }
        }
    }
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];

    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    process_sentence(sentence);

    printf("Sentiment analysis:\n");
    for (int i = 0; i < NUM_SENTIMENTS; i++) {
        if (sentiments[i].score > 0) {
            printf("%s: %d\n", sentiments[i].sentiment, sentiments[i].score);
        }
    }

    return 0;
}