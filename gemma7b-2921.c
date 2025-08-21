//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: irregular
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

#define SENTIMENT_ANALYSIS 1
#define MAX_WORDS 1000

typedef struct SentimentWord {
    char *word;
    int sentiment;
    struct SentimentWord *next;
} SentimentWord;

SentimentWord *createSentimentWord(char *word, int sentiment) {
    SentimentWord *newWord = malloc(sizeof(SentimentWord));
    newWord->word = strdup(word);
    newWord->sentiment = sentiment;
    newWord->next = NULL;
    return newWord;
}

void analyzeSentiment(char *text) {
    SentimentWord *wordList = NULL;
    char *words[MAX_WORDS];
    int wordCount = 0;

    // Tokenize the text
    words[wordCount++] = strtok(text, " ");
    while (words[wordCount] = strtok(NULL, " ")) {
        wordCount++;
    }

    // Create a sentiment word list
    for (int i = 0; i < wordCount; i++) {
        char *word = words[i];
        int sentiment = sentimentScore(word);
        wordList = createSentimentWord(word, sentiment);
    }

    // Analyze sentiment of the text
    int overallSentiment = calculateSentiment(wordList);
    printf("Overall sentiment of the text: %d\n", overallSentiment);
}

int sentimentScore(char *word) {
    // Sentiment score for each word
    int score = 0;
    if (strcmp(word, "happy") == 0) {
        score = 5;
    } else if (strcmp(word, "sad") == 0) {
        score = -5;
    } else if (strcmp(word, "good") == 0) {
        score = 3;
    } else if (strcmp(word, "bad") == 0) {
        score = -3;
    } else {
        score = 0;
    }
    return score;
}

int calculateSentiment(SentimentWord *wordList) {
    int sentiment = 0;
    for (SentimentWord *word = wordList; word; word = word->next) {
        sentiment += word->sentiment;
    }
    return sentiment;
}

int main() {
    analyzeSentiment("I am happy today.");
    analyzeSentiment("I am sad today.");
    analyzeSentiment("The weather is good.");
    analyzeSentiment("The weather is bad.");
    return 0;
}