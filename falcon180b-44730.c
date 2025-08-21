//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCE_LEN 1000
#define MAX_WORD_LEN 50
#define MAX_SENTIMENT_WORDS 1000
#define MAX_SENTIMENT_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} SentimentWord;

int main() {
    FILE *inputFile;
    char sentence[MAX_SENTENCE_LEN];
    int sentenceLen;
    SentimentWord sentimentWords[MAX_SENTIMENT_WORDS];
    int numSentimentWords = 0;
    int i, j;

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    while (fgets(sentence, MAX_SENTENCE_LEN, inputFile)!= NULL) {
        sentenceLen = strlen(sentence);
        for (i = 0; i < sentenceLen; i++) {
            if (isspace(sentence[i])) {
                sentence[i] = '\0';
            }
        }

        for (i = 0; i < sentenceLen; i++) {
            if (isalpha(sentence[i])) {
                j = 0;
                while (isalpha(sentence[i + j]) && j < MAX_WORD_LEN - 1) {
                    j++;
                }
                sentimentWords[numSentimentWords].word[j] = '\0';
                strncpy(sentimentWords[numSentimentWords].word, &sentence[i], j);
                sentimentWords[numSentimentWords].count = 0;
                numSentimentWords++;
            }
        }
    }

    fclose(inputFile);

    for (i = 0; i < numSentimentWords; i++) {
        if (strcmp(sentimentWords[i].word, "happy") == 0) {
            sentimentWords[i].count++;
        } else if (strcmp(sentimentWords[i].word, "sad") == 0) {
            sentimentWords[i].count--;
        }
    }

    for (i = 0; i < numSentimentWords; i++) {
        if (sentimentWords[i].count > 0) {
            printf("%s: %d\n", sentimentWords[i].word, sentimentWords[i].count);
        }
    }

    return 0;
}