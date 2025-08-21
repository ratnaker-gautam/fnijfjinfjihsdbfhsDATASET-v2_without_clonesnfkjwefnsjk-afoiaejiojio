//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: medieval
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

Sentiment sentiments[NUM_SENTIMENTS] = {
    {"joy", 1},
    {"sorrow", -1},
    {"anger", -1}
};

int analyze_sentiment(char* sentence) {
    int total_score = 0;
    int i;

    for (i = 0; i < NUM_SENTIMENTS; i++) {
        char* keyword = sentiments[i].keyword;
        int keyword_length = strlen(keyword);
        int j;

        for (j = 0; j <= strlen(sentence) - keyword_length; j++) {
            if (strncmp(sentence + j, keyword, keyword_length) == 0) {
                total_score += sentiments[i].score;
                break;
            }
        }
    }

    return total_score;
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];

    printf("Enter a sentence to analyze its sentiment:\n");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    int sentiment_score = analyze_sentiment(sentence);

    if (sentiment_score > 0) {
        printf("The sentence expresses joy.\n");
    } else if (sentiment_score < 0) {
        printf("The sentence expresses sorrow or anger.\n");
    } else {
        printf("The sentence does not express any sentiment.\n");
    }

    return 0;
}