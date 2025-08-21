//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_WORD_LENGTH 50
#define NUM_SENTIMENTS 6

typedef struct {
    char *name;
    int value;
} Sentiment;

Sentiment sentiments[NUM_SENTIMENTS] = {{"joy", 1}, {"sadness", -1}, {"anger", -1}, {"fear", -1}, {"disgust", -1}, {"surprise", 1}};

int get_sentiment_index(char *sentiment_name) {
    int i;
    for (i = 0; i < NUM_SENTIMENTS; i++) {
        if (strcmp(sentiment_name, sentiments[i].name) == 0) {
            return i;
        }
    }
    return -1;
}

int analyze_sentiment(char *sentence) {
    int sentiment_index = 0;
    int total_sentiment = 0;
    char *word;
    int word_length;

    word = strtok(sentence, " ");
    while (word!= NULL) {
        word_length = strlen(word);
        if (word_length > MAX_WORD_LENGTH) {
            word_length = MAX_WORD_LENGTH;
        }
        if (isalpha(word[0])) {
            sentiment_index = get_sentiment_index(word);
            if (sentiment_index >= 0) {
                total_sentiment += sentiments[sentiment_index].value;
            }
        }
        word = strtok(NULL, " ");
    }

    return total_sentiment;
}

int main() {
    FILE *input_file;
    char sentence[MAX_SENTENCE_LENGTH];
    int sentiment_score;

    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: could not open input file.\n");
        exit(1);
    }

    while (fgets(sentence, MAX_SENTENCE_LENGTH, input_file)!= NULL) {
        if (strlen(sentence) > MAX_SENTENCE_LENGTH) {
            printf("Error: sentence is too long (max %d characters).\n", MAX_SENTENCE_LENGTH);
            continue;
        }
        sentiment_score = analyze_sentiment(sentence);
        printf("Sentiment score for '%s': %d\n", sentence, sentiment_score);
    }

    fclose(input_file);
    return 0;
}