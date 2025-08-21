//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_WORD_LENGTH 20
#define MAX_SENTENCES 1000
#define MAX_WORDS 10000

typedef struct {
    char word[MAX_WORD_LENGTH+1];
    int count;
} WordCount;

void initializeWordCounts(WordCount *wordCounts) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        wordCounts[i].count = 0;
    }
}

void updateWordCounts(WordCount *wordCounts, char *word) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (strcmp(wordCounts[i].word, word) == 0) {
            wordCounts[i].count++;
            return;
        }
    }
    strcpy(wordCounts[0].word, word);
    wordCounts[0].count = 1;
}

int main() {
    FILE *fp;
    char sentence[MAX_SENTENCE_LENGTH+1];
    int numSentences = 0;
    WordCount wordCounts[MAX_WORDS];

    initializeWordCounts(wordCounts);

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(sentence, MAX_SENTENCE_LENGTH, fp)!= NULL) {
        char *token;
        char word[MAX_WORD_LENGTH+1];
        int i;

        numSentences++;

        token = strtok(sentence, ",.?!;:");
        while (token!= NULL) {
            strcpy(word, token);
            for (i = 0; i < strlen(word); i++) {
                word[i] = tolower(word[i]);
            }
            updateWordCounts(wordCounts, word);
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(fp);

    printf("Number of sentences: %d\n", numSentences);

    int maxCount = 0;
    for (int i = 0; i < MAX_WORDS; i++) {
        if (wordCounts[i].count > maxCount) {
            maxCount = wordCounts[i].count;
        }
    }

    printf("Most frequent word count: %d\n", maxCount);

    return 0;
}