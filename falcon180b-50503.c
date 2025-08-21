//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: inquisitive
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
    int sentiment_score = 0;
    int word_count = 0;
    char *token;
    int i;

    token = strtok(sentence, " ");
    while (token!= NULL) {
        word_count++;
        i = get_sentiment_index(token);
        if (i!= -1) {
            sentiment_score += sentiments[i].value;
        }
        token = strtok(NULL, " ");
    }

    if (word_count > 0) {
        return sentiment_score / word_count;
    } else {
        return 0;
    }
}

int main(int argc, char *argv[]) {
    FILE *input_file;
    char sentence[MAX_SENTENCE_LENGTH];
    int total_sentiment_score = 0;
    int num_sentences = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error opening file '%s'.\n", argv[1]);
        return 1;
    }

    while (fgets(sentence, MAX_SENTENCE_LENGTH, input_file)!= NULL) {
        int sentiment_score = analyze_sentiment(sentence);
        total_sentiment_score += sentiment_score;
        num_sentences++;
    }

    fclose(input_file);

    printf("Total sentiment score: %d\n", total_sentiment_score);
    printf("Average sentiment score per sentence: %.2f\n", (float)total_sentiment_score / num_sentences);

    return 0;
}