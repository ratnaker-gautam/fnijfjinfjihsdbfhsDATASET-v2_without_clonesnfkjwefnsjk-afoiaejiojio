//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_WORD_LENGTH 50
#define NUM_SENTIMENTS 6

typedef struct {
    char *word;
    int sentiment;
} WordSentiment;

WordSentiment sentiments[NUM_SENTIMENTS] = {
    {"happy", 1},
    {"sad", -1},
    {"angry", -1},
    {"excited", 1},
    {"bored", -1},
    {"confused", 0}
};

int get_sentiment(char *sentence) {
    int sentiment = 0;
    int num_words = 0;
    char *word;
    int i;

    word = strtok(sentence, " ");
    while (word!= NULL) {
        num_words++;
        for (i = 0; i < NUM_SENTIMENTS; i++) {
            if (strcmp(word, sentiments[i].word) == 0) {
                sentiment += sentiments[i].sentiment;
                break;
            }
        }
        word = strtok(NULL, " ");
    }

    if (num_words == 0) {
        sentiment = 0;
    } else {
        sentiment /= num_words;
    }

    return sentiment;
}

int main(int argc, char *argv[]) {
    FILE *input_file;
    char sentence[MAX_SENTENCE_LENGTH];
    int sentiment;

    if (argc!= 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    while (fgets(sentence, MAX_SENTENCE_LENGTH, input_file)!= NULL) {
        if (strlen(sentence) > MAX_SENTENCE_LENGTH - 1) {
            printf("Sentence too long: %s\n", sentence);
            continue;
        }

        sentiment = get_sentiment(sentence);
        printf("Sentiment: %d\n", sentiment);
    }

    fclose(input_file);
    return 0;
}