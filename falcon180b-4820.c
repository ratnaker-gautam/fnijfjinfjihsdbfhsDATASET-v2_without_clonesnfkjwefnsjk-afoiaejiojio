//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define NUM_SENTIMENTS 3

typedef struct {
    char* keyword;
    int score;
} Sentiment;

Sentiment sentiments[NUM_SENTIMENTS] = {{"happy", 1}, {"sad", -1}, {"angry", -1}};

int analyze_sentence(char* sentence) {
    int total_score = 0;
    int i;

    for (i = 0; i < NUM_SENTIMENTS; i++) {
        int keyword_length = strlen(sentiments[i].keyword);
        int j;

        for (j = 0; j <= strlen(sentence) - keyword_length; j++) {
            if (strncasecmp(sentence + j, sentiments[i].keyword, keyword_length) == 0) {
                total_score += sentiments[i].score;
                break;
            }
        }
    }

    return total_score;
}

int main() {
    char input_buffer[MAX_SENTENCE_LENGTH];
    char* input_ptr = input_buffer;
    int input_length = 0;
    int sentence_count = 0;
    int total_sentiment_score = 0;

    printf("Enter your text:\n");
    fgets(input_buffer, MAX_SENTENCE_LENGTH, stdin);

    input_ptr = input_buffer;
    while (*input_ptr!= '\0') {
        if (*input_ptr == '.' || *input_ptr == '!' || *input_ptr == '?') {
            *input_ptr = '\0';
            total_sentiment_score += analyze_sentence(input_buffer);
            sentence_count++;
            input_ptr++;
            input_length = 0;
        } else {
            if (input_length >= MAX_SENTENCE_LENGTH - 1) {
                *input_ptr = '\0';
                total_sentiment_score += analyze_sentence(input_buffer);
                sentence_count++;
                input_ptr++;
                input_length = 0;
            } else {
                input_length++;
                input_ptr++;
            }
        }
    }

    if (input_length > 0) {
        total_sentiment_score += analyze_sentence(input_buffer);
        sentence_count++;
    }

    printf("Total number of sentences analyzed: %d\n", sentence_count);
    printf("Total sentiment score: %d\n", total_sentiment_score);

    return 0;
}