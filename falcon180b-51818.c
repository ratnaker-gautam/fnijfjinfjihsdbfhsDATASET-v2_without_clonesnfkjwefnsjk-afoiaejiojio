//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20
#define MIN_WORD_LENGTH 3

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

typedef struct {
    WordFrequency words[MAX_WORDS];
    int numWords;
} SentimentAnalysis;

int compareWords(const void* a, const void* b) {
    WordFrequency* wordA = (WordFrequency*)a;
    WordFrequency* wordB = (WordFrequency*)b;
    return strcmp(wordA->word, wordB->word);
}

void addWord(SentimentAnalysis* analysis, char* word) {
    if (analysis->numWords >= MAX_WORDS) {
        return;
    }
    WordFrequency* newWord = &analysis->words[analysis->numWords];
    strcpy(newWord->word, word);
    newWord->frequency = 1;
    analysis->numWords++;
}

void analyzeSentiment(char* text) {
    SentimentAnalysis analysis;
    analysis.numWords = 0;
    char* word = strtok(text, ",.!?;:");
    while (word!= NULL) {
        if (strlen(word) >= MIN_WORD_LENGTH) {
            WordFrequency* existingWord = bsearch(word, analysis.words, analysis.numWords, sizeof(WordFrequency), compareWords);
            if (existingWord == NULL) {
                addWord(&analysis, word);
            } else {
                existingWord->frequency++;
            }
        }
        word = strtok(NULL, ",.!?;:");
    }
    qsort(analysis.words, analysis.numWords, sizeof(WordFrequency), compareWords);
    printf("Sentiment Analysis:\n");
    for (int i = 0; i < analysis.numWords; i++) {
        printf("%s: %d\n", analysis.words[i].word, analysis.words[i].frequency);
    }
}

int main() {
    char* text = "I love you more than words can say. You are the sunshine in my life, the breath in my body, and the beat in my heart. I promise to cherish and love you until the end of time.";
    analyzeSentiment(text);
    return 0;
}