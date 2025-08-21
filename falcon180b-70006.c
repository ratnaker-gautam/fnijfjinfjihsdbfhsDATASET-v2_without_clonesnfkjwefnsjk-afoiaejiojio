//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <assert.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_WORD_LENGTH 20
#define MAX_WORD_COUNT 100
#define MAX_SENTIMENT_COUNT 3

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

typedef struct {
    char sentiment[MAX_WORD_LENGTH];
    int count;
} SentimentCount;

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    char sentence[MAX_SENTENCE_LENGTH];
    char word[MAX_WORD_LENGTH];
    int word_count = 0;
    int sentiment_count = 0;
    WordCount word_counts[MAX_WORD_COUNT] = { 0 };
    SentimentCount sentiment_counts[MAX_SENTIMENT_COUNT] = { 0 };

    while (fgets(sentence, MAX_SENTENCE_LENGTH, file)!= NULL) {
        char *token = strtok(sentence, " ");
        while (token!= NULL) {
            strcpy(word, token);
            tolower(word);
            int i;
            for (i = 0; i < sentiment_count; i++) {
                if (strcmp(word, sentiment_counts[i].sentiment) == 0) {
                    sentiment_counts[i].count++;
                    break;
                }
            }
            if (i == sentiment_count) {
                strcpy(sentiment_counts[sentiment_count].sentiment, word);
                sentiment_counts[sentiment_count].count = 1;
                sentiment_count++;
            }
            int j;
            for (j = 0; j < word_count; j++) {
                if (strcmp(word, word_counts[j].word) == 0) {
                    word_counts[j].count++;
                    break;
                }
            }
            if (j == word_count) {
                strcpy(word_counts[word_count].word, word);
                word_counts[word_count].count = 1;
                word_count++;
            }
            token = strtok(NULL, " ");
        }
    }

    fclose(file);

    printf("Word Count:\n");
    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    printf("\nSentiment Count:\n");
    for (int i = 0; i < sentiment_count; i++) {
        printf("%s: %d\n", sentiment_counts[i].sentiment, sentiment_counts[i].count);
    }

    return 0;
}