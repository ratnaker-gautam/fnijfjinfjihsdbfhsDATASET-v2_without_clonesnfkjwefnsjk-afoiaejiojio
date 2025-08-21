//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_WORD_LENGTH 50
#define NUM_SENTIMENTS 3

typedef struct {
    char word[MAX_WORD_LENGTH];
    int score;
} WordScore;

typedef struct {
    WordScore words[MAX_SENTENCE_LENGTH];
    int numWords;
    int totalScore;
} Sentiment;

void initSentiment(Sentiment* sentiment) {
    sentiment->numWords = 0;
    sentiment->totalScore = 0;
}

void addWord(Sentiment* sentiment, const char* word, int score) {
    if (sentiment->numWords >= MAX_SENTENCE_LENGTH) {
        return;
    }

    WordScore* ws = &sentiment->words[sentiment->numWords];
    strcpy(ws->word, word);
    ws->score = score;

    sentiment->numWords++;
    sentiment->totalScore += score;
}

void printSentiment(const Sentiment* sentiment) {
    printf("Total words: %d\n", sentiment->numWords);
    printf("Total score: %d\n", sentiment->totalScore);

    for (int i = 0; i < sentiment->numWords; i++) {
        printf("%s: %d\n", sentiment->words[i].word, sentiment->words[i].score);
    }
}

int main() {
    Sentiment sentiment;
    initSentiment(&sentiment);

    char sentence[MAX_SENTENCE_LENGTH];
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    char* token = strtok(sentence, " ");
    while (token!= NULL) {
        char* word = token;
        int score = 0;

        while (isalpha(*word)) {
            if (isupper(*word)) {
                score += 2;
            } else {
                score += 1;
            }
            word++;
        }

        addWord(&sentiment, word, score);
        token = strtok(NULL, " ");
    }

    printSentiment(&sentiment);

    return 0;
}