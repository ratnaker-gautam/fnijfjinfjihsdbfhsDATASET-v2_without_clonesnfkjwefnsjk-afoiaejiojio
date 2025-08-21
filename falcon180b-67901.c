//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_WORD_LENGTH 20
#define SENTIMENT_THRESHOLD 0.5
#define POSITIVE_SENTIMENT 1
#define NEGATIVE_SENTIMENT -1
#define NEUTRAL_SENTIMENT 0

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int getSentiment(char *sentence) {
    int positiveWords = 0;
    int negativeWords = 0;

    char *word = strtok(sentence, " ");
    while (word!= NULL) {
        if (strcmp(word, "happy") == 0 || strcmp(word, "joy") == 0) {
            positiveWords++;
        } else if (strcmp(word, "sad") == 0 || strcmp(word, "anger") == 0) {
            negativeWords++;
        }
        word = strtok(NULL, " ");
    }

    if (positiveWords > negativeWords) {
        return POSITIVE_SENTIMENT;
    } else if (negativeWords > positiveWords) {
        return NEGATIVE_SENTIMENT;
    } else {
        return NEUTRAL_SENTIMENT;
    }
}

void analyzeSentiment(char *filename) {
    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    char sentence[MAX_SENTENCE_LENGTH];
    while (fgets(sentence, MAX_SENTENCE_LENGTH, file)!= NULL) {
        int sentiment = getSentiment(sentence);
        printf("%d\n", sentiment);
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    analyzeSentiment(argv[1]);

    return 0;
}