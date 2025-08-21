//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000
#define MAX_SENTENCE_LENGTH 500
#define MAX_SENTENCES 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int score; // Sentiment score
} SentimentWord;

typedef struct {
    SentimentWord words[MAX_WORDS];
    int count;
} SentimentDictionary;

typedef struct {
    char sentences[MAX_SENTENCES][MAX_SENTENCE_LENGTH];
    int count;
} SentenceCollection;

void initializeDictionary(SentimentDictionary* dict) {
    dict->count = 0;

    // Adding some sample words to the dictionary
    strcpy(dict->words[dict->count].word, "happy");
    dict->words[dict->count++].score = 2;

    strcpy(dict->words[dict->count].word, "joy");
    dict->words[dict->count++].score = 2;

    strcpy(dict->words[dict->count].word, "sad");
    dict->words[dict->count++].score = -2;

    strcpy(dict->words[dict->count].word, "angry");
    dict->words[dict->count++].score = -2;

    strcpy(dict->words[dict->count].word, "neutral");
    dict->words[dict->count++].score = 0;

    // You may add more words to enhance the dictionary
}

void addSentence(SentenceCollection* collection, const char* sentence) {
    if (collection->count < MAX_SENTENCES) {
        strncpy(collection->sentences[collection->count++], sentence, MAX_SENTENCE_LENGTH);
    } else {
        printf("Sentence collection is full, cannot add more.\n");
    }
}

int analyzeSentiment(SentimentDictionary* dict, const char* sentence) {
    int score = 0;
    char* token = strtok(sentence, " ");

    while (token != NULL) {
        for (int i = 0; i < dict->count; i++) {
            if (strcasecmp(dict->words[i].word, token) == 0) {
                score += dict->words[i].score;
            }
        }
        token = strtok(NULL, " ");
    }

    return score;
}

void printSentimentResult(int score) {
    if (score > 0) {
        printf("Net Sentiment: Positive (%d)\n", score);
    } else if (score < 0) {
        printf("Net Sentiment: Negative (%d)\n", score);
    } else {
        printf("Net Sentiment: Neutral (0)\n");
    }
}

void analyzeText(SentenceCollection* collection, SentimentDictionary* dict) {
    printf("\n--- Sentiment Analysis Results ---\n");
    for (int i = 0; i < collection->count; i++) {
        printf("Analyzing Sentence: \"%s\"\n", collection->sentences[i]);
        int score = analyzeSentiment(dict, collection->sentences[i]);
        printSentimentResult(score);
    }
}

int main() {
    SentimentDictionary dict;
    SentenceCollection collection;

    initializeDictionary(&dict);
    collection.count = 0;

    // A few sentences akin to the musings of Holmes
    addSentence(&collection, "I am happy and filled with joy");
    addSentence(&collection, "The sad tale of the lost cat");
    addSentence(&collection, "It is a neutral moment in time");
    addSentence(&collection, "His anger is palpable");

    analyzeText(&collection, &dict);

    return 0;
}