//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 1000
#define NUM_SENTIMENTS 3

enum sentiment {
    POSITIVE,
    NEGATIVE,
    NEUTRAL
};

struct sentiment_score {
    enum sentiment sentiment;
    int score;
};

void analyze_sentiment(char* sentence, struct sentiment_score* scores) {
    int i;
    int total_pos_words = 0;
    int total_neg_words = 0;

    char* words[MAX_SENTENCE_LENGTH];
    int num_words = 0;

    char* token = strtok(sentence, " ");
    while (token!= NULL) {
        if (num_words >= MAX_SENTENCE_LENGTH) {
            break;
        }
        words[num_words++] = token;
        token = strtok(NULL, " ");
    }

    for (i = 0; i < num_words; i++) {
        if (strcmp(words[i], "happy") == 0 || strcmp(words[i], "joy") == 0 || strcmp(words[i], "love") == 0) {
            total_pos_words++;
        } else if (strcmp(words[i], "sad") == 0 || strcmp(words[i], "anger") == 0 || strcmp(words[i], "hate") == 0) {
            total_neg_words++;
        }
    }

    scores[POSITIVE].score = total_pos_words;
    scores[NEGATIVE].score = total_neg_words;
    scores[NEUTRAL].score = num_words - total_pos_words - total_neg_words;
}

int main() {
    char input_sentence[MAX_SENTENCE_LENGTH];
    struct sentiment_score scores[NUM_SENTIMENTS];

    printf("Enter a sentence: ");
    fgets(input_sentence, MAX_SENTENCE_LENGTH, stdin);

    analyze_sentiment(input_sentence, scores);

    printf("Sentiment analysis:\n");
    printf("Positive: %d\n", scores[POSITIVE].score);
    printf("Negative: %d\n", scores[NEGATIVE].score);
    printf("Neutral: %d\n", scores[NEUTRAL].score);

    return 0;
}