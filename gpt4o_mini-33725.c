//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: synchronous
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_WORDS_IN_TEXT 500
#define MAX_POSITIVE_WORDS 10
#define MAX_NEGATIVE_WORDS 10

// Function declarations
void toLowerCase(char *str);
void analyzeSentiment(char words[][MAX_WORD_LENGTH], int wordCount);
void getWords(char *text, char words[][MAX_WORD_LENGTH], int *wordCount);
int isPositiveWord(char *word);
int isNegativeWord(char *word);

const char *positiveWords[MAX_POSITIVE_WORDS] = {
    "happy", "great", "fantastic", "awesome", "good", "love", "excellent", "joy", "wonderful", "amazing"
};

const char *negativeWords[MAX_NEGATIVE_WORDS] = {
    "sad", "bad", "terrible", "horrible", "hate", "awful", "worst", "angry", "dislike", "mad"
};

int main() {
    char inputText[1000];
    char words[MAX_WORDS_IN_TEXT][MAX_WORD_LENGTH];
    int wordCount = 0;

    printf("Enter text for sentiment analysis: ");
    fgets(inputText, sizeof(inputText), stdin);
    
    getWords(inputText, words, &wordCount);
    analyzeSentiment(words, wordCount);

    return 0;
}

// Convert string to lower case
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Get words from input text
void getWords(char *text, char words[][MAX_WORD_LENGTH], int *wordCount) {
    char *token = strtok(text, " ,.!?;\n");
    while (token != NULL && *wordCount < MAX_WORDS_IN_TEXT) {
        toLowerCase(token);
        strcpy(words[*wordCount], token);
        (*wordCount)++;
        token = strtok(NULL, " ,.!?;\n");
    }
}

// Analyze sentiment based on positive and negative words
void analyzeSentiment(char words[][MAX_WORD_LENGTH], int wordCount) {
    int positiveCount = 0;
    int negativeCount = 0;

    for (int i = 0; i < wordCount; i++) {
        if (isPositiveWord(words[i])) {
            positiveCount++;
        } else if (isNegativeWord(words[i])) {
            negativeCount++;
        }
    }

    printf("Total Positive Words: %d\n", positiveCount);
    printf("Total Negative Words: %d\n", negativeCount);

    if (positiveCount > negativeCount) {
        printf("Overall Sentiment: Positive\n");
    } else if (negativeCount > positiveCount) {
        printf("Overall Sentiment: Negative\n");
    } else {
        printf("Overall Sentiment: Neutral\n");
    }
}

// Check if the word is positive
int isPositiveWord(char *word) {
    for (int i = 0; i < MAX_POSITIVE_WORDS; i++) {
        if (strcmp(word, positiveWords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

// Check if the word is negative
int isNegativeWord(char *word) {
    for (int i = 0; i < MAX_NEGATIVE_WORDS; i++) {
        if (strcmp(word, negativeWords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}