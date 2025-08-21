//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_SENTENCE_LENGTH 256
#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

typedef struct {
    WordCount words[MAX_WORDS];
    int numWords;
} SentimentAnalysis;

void initializeWordCounts(WordCount words[], int numWords) {
    for (int i = 0; i < numWords; i++) {
        strcpy(words[i].word, "");
        words[i].count = 0;
    }
}

void addWord(WordCount *wordCounts, int numWords, char *word) {
    for (int i = 0; i < numWords; i++) {
        if (strcmp(wordCounts[i].word, word) == 0) {
            wordCounts[i].count++;
            return;
        }
    }

    strcpy(wordCounts[numWords - 1].word, word);
    wordCounts[numWords - 1].count = 1;
    numWords++;
}

void printWordCounts(WordCount words[], int numWords) {
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    char input[MAX_SENTENCE_LENGTH];
    char word[MAX_WORD_LENGTH];
    SentimentAnalysis sentiment = { { "" }, 0 };

    printf("Enter a sentence: ");
    fgets(input, MAX_SENTENCE_LENGTH, stdin);

    char *token = strtok(input, ",.?!;:");
    while (token!= NULL) {
        if (strlen(token) > 0) {
            addWord(sentiment.words, sentiment.numWords, token);
        }
        token = strtok(NULL, ",.?!;:");
    }

    printf("Word Counts:\n");
    printWordCounts(sentiment.words, sentiment.numWords);

    return 0;
}