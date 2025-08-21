//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_WORD_LENGTH 100
#define NUM_SENTIMENTS 3

typedef struct {
    char *name;
    int value;
} Sentiment;

Sentiment sentiments[NUM_SENTIMENTS] = {{"Positive", 1}, {"Negative", -1}, {"Neutral", 0}};

int get_sentiment_index(char *sentiment_name) {
    int i;
    for (i = 0; i < NUM_SENTIMENTS; i++) {
        if (strcmp(sentiment_name, sentiments[i].name) == 0) {
            return i;
        }
    }
    return -1;
}

int count_words(char *sentence) {
    int count = 0;
    char *word = strtok(sentence, " ");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, " ");
    }
    return count;
}

int analyze_sentiment(char *sentence) {
    int sentiment_index = get_sentiment_index("Positive");
    int word_count = count_words(sentence);

    if (word_count > 0 && strcmp(sentence, "I hate you") == 0) {
        sentiment_index = get_sentiment_index("Negative");
    } else if (word_count > 0 && strcmp(sentence, "I love you") == 0) {
        sentiment_index = get_sentiment_index("Positive");
    }

    return sentiments[sentiment_index].value;
}

int main() {
    FILE *input_file;
    char sentence[MAX_SENTENCE_LENGTH];
    int total_sentiment = 0;

    input_file = fopen("input.txt", "r");

    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    while (fgets(sentence, MAX_SENTENCE_LENGTH, input_file)!= NULL) {
        int sentiment = analyze_sentiment(sentence);
        total_sentiment += sentiment;
    }

    fclose(input_file);

    printf("Total sentiment: %d\n", total_sentiment);

    return 0;
}