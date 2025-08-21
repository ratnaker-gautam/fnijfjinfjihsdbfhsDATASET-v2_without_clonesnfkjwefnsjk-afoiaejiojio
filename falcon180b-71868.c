//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_WORDS_IN_SENTENCE 100

typedef struct {
    char *word;
    int sentiment;
} WordSentiment;

int getSentiment(char *word) {
    int sentiment = 0;
    if (strcmp(word, "happy") == 0) {
        sentiment = 1;
    } else if (strcmp(word, "sad") == 0) {
        sentiment = -1;
    } else if (strcmp(word, "angry") == 0) {
        sentiment = -2;
    } else if (strcmp(word, "excited") == 0) {
        sentiment = 2;
    }
    return sentiment;
}

void analyzeSentence(char *sentence, int *totalSentiment) {
    char *word = strtok(sentence, " ");
    while (word!= NULL) {
        WordSentiment ws = {word, getSentiment(word)};
        totalSentiment += ws.sentiment;
        word = strtok(NULL, " ");
    }
}

int main() {
    char input[MAX_SENTENCE_LENGTH];
    int totalSentiment = 0;

    printf("Enter a sentence: ");
    fgets(input, MAX_SENTENCE_LENGTH, stdin);

    analyzeSentence(input, &totalSentiment);

    if (totalSentiment > 0) {
        printf("The sentence has a positive sentiment.\n");
    } else if (totalSentiment < 0) {
        printf("The sentence has a negative sentiment.\n");
    } else {
        printf("The sentence has a neutral sentiment.\n");
    }

    return 0;
}