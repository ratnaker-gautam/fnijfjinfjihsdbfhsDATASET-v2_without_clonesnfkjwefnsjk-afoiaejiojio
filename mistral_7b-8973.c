//MISTRAL-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define WORD_LENGTH 20

typedef struct {
    char word[WORD_LENGTH];
    int sentiment;
} Word;

Word dictionary[] = {
    {"happy", 1},
    {"joyful", 1},
    {"excited", 1},
    {"love", 1},
    {"nice", 1},
    {"positive", 1},
    {"good", 1},

    {"sad", -1},
    {"depressed", -1},
    {"angry", -1},
    {"hate", -1},
    {"negative", -1},
    {"bad", -1},
    {"terrible", -1}
};

int main() {
    char line[1024];
    int total_sentiment = 0;
    int num_words = 0;
    char word[WORD_LENGTH];

    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *token = strtok(line, " .,\n\t");
        while (token != NULL) {
            strcpy(word, token);
            for (int i = 0; i < sizeof(dictionary) / sizeof(Word); i++) {
                if (strcasecmp(word, dictionary[i].word) == 0) {
                    total_sentiment += dictionary[i].sentiment;
                    num_words++;
                    break;
                }
            }
            token = strtok(NULL, " .,\n\t");
        }
        printf("\nText sentiment: %d\n", total_sentiment);
        total_sentiment = 0;
        num_words = 0;
    }

    return 0;
}