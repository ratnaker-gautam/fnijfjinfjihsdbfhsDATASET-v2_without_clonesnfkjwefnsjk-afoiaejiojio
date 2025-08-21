//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_LENGTH 1024
#define MAX_WORD_LENGTH 100
#define MAX_WORDS 200

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

WordCount wordList[MAX_WORDS];
int wordCount = 0;

void toLowerCase(char *str) {
    for(int i = 0; str[i]; i++){
        str[i] = tolower(str[i]);
    }
}

void tokenizeAndCount(char *text) {
    char *token = strtok(text, " ,.!?;:\"()[]{}<>'\n");
    while (token != NULL) {
        toLowerCase(token);
        int found = 0;

        for (int i = 0; i < wordCount; i++) {
            if (strcmp(wordList[i].word, token) == 0) {
                wordList[i].count++;
                found = 1;
                break;
            }
        }

        if (!found && wordCount < MAX_WORDS) {
            strcpy(wordList[wordCount].word, token);
            wordList[wordCount].count = 1;
            wordCount++;
        }
        token = strtok(NULL, " ,.!?;:\"()[]{}<>'\n");
    }
}

int getSentimentScore(char *word) {
    // Simple sentiment words - positive and negative
    const char *positiveWords[] = {"good", "happy", "wonderful", "excellent", "fantastic", "love", "great", "positive"};
    const char *negativeWords[] = {"bad", "sad", "terrible", "awful", "hate", "negative", "poor", "worst"};
    
    for (int i = 0; i < sizeof(positiveWords) / sizeof(positiveWords[0]); i++) {
        if (strcmp(word, positiveWords[i]) == 0) {
            return 1;  // Positive sentiment
        }
    }

    for (int i = 0; i < sizeof(negativeWords) / sizeof(negativeWords[0]); i++) {
        if (strcmp(word, negativeWords[i]) == 0) {
            return -1; // Negative sentiment
        }
    }

    return 0; // Neutral sentiment
}

void analyzeSentiment() {
    int totalScore = 0;

    printf("\nSentiment Analysis Results:\n");
    printf("---------------------------\n");

    for (int i = 0; i < wordCount; i++) {
        int sentimentScore = getSentimentScore(wordList[i].word);
        totalScore += sentimentScore * wordList[i].count;

        printf("Word: '%s' Count: %d Sentiment Score: %d\n", wordList[i].word, wordList[i].count, sentimentScore);
    }

    if (totalScore > 0) {
        printf("\nOverall sentiment of the text is: Positive\n");
    } else if (totalScore < 0) {
        printf("\nOverall sentiment of the text is: Negative\n");
    } else {
        printf("\nOverall sentiment of the text is: Neutral\n");
    }
}

int main() {
    char inputText[MAX_TEXT_LENGTH];
    
    printf("Welcome to the Sentiment Analysis Tool!\n");
    printf("Please enter your text (max %d characters):\n", MAX_TEXT_LENGTH - 1);
    
    // Reading input while ensuring to not exceed the limit
    if (fgets(inputText, MAX_TEXT_LENGTH, stdin) == NULL) {
        fprintf(stderr, "Error reading input.\n");
        return 1;
    }

    tokenizeAndCount(inputText);
    analyzeSentiment();

    return 0;
}