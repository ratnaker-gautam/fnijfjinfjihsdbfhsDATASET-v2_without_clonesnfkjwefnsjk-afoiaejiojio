//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_WORDS 100
#define POSITIVE_SCORE 1
#define NEGATIVE_SCORE -1
#define NEUTRAL_SCORE 0

typedef struct {
    char *word;
    int score;
} WordScore;

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int getSentimentScore(char *sentence) {
    int score = 0;
    int wordCount = 0;
    char *word = strtok(sentence, " ");
    while (word!= NULL) {
        if (strlen(word) > 0) {
            wordCount++;
            if (isupper(word[0])) {
                score += POSITIVE_SCORE;
            } else if (islower(word[0])) {
                score += NEGATIVE_SCORE;
            }
        }
        word = strtok(NULL, " ");
    }
    if (wordCount == 0) {
        score = NEUTRAL_SCORE;
    }
    return score;
}

void printWordScores(WordScore *wordScores, int numWords) {
    qsort(wordScores, numWords, sizeof(WordScore), compareWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordScores[i].word, wordScores[i].score);
    }
}

int main() {
    char input[MAX_SENTENCE_LENGTH];
    printf("Enter a sentence: ");
    fgets(input, MAX_SENTENCE_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0';

    char *words[MAX_WORDS];
    int numWords = 0;
    char *token = strtok(input, " ");
    while (token!= NULL && numWords < MAX_WORDS) {
        words[numWords++] = token;
        token = strtok(NULL, " ");
    }

    WordScore wordScores[MAX_WORDS];
    for (int i = 0; i < numWords; i++) {
        wordScores[i].word = words[i];
        wordScores[i].score = getSentimentScore(words[i]);
    }

    printWordScores(wordScores, numWords);

    return 0;
}