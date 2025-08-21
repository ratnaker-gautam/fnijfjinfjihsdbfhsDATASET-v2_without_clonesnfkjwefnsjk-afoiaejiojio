//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define NUM_SENTIMENTS 6

typedef struct {
    char *name;
    int value;
} Sentiment;

Sentiment sentiments[NUM_SENTIMENTS] = {
    {"joy", 1},
    {"sadness", -1},
    {"anger", -1},
    {"fear", -1},
    {"surprise", 1},
    {"disgust", -1}
};

int get_sentiment_value(char *sentiment_name) {
    int i;
    for (i = 0; i < NUM_SENTIMENTS; i++) {
        if (strcmp(sentiment_name, sentiments[i].name) == 0) {
            return sentiments[i].value;
        }
    }
    return 0;
}

int analyze_sentiment(char *sentence) {
    int total_value = 0;
    char *word;
    char *token;
    int i;

    token = strtok(sentence, " ");
    while (token!= NULL) {
        word = token;
        for (i = 0; i < strlen(word); i++) {
            if (isalpha(word[i])) {
                word[i] = tolower(word[i]);
            }
        }
        total_value += get_sentiment_value(word);
        token = strtok(NULL, " ");
    }

    return total_value;
}

int main(int argc, char *argv[]) {
    FILE *input_file;
    char sentence[MAX_SENTENCE_LENGTH];
    int sentiment_value;

    if (argc!= 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(sentence, MAX_SENTENCE_LENGTH, input_file)!= NULL) {
        sentiment_value = analyze_sentiment(sentence);
        printf("%d\n", sentiment_value);
    }

    fclose(input_file);
    return 0;
}