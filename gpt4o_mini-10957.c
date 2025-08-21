//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT 1000
#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int score; // positive or negative score
} SentimentWord;

SentimentWord sentimentWords[] = {
    {"happy", 1},
    {"joy", 1},
    {"great", 1},
    {"good", 1},
    {"wonderful", 1},
    {"excellent", 1},
    {"sad", -1},
    {"bad", -1},
    {"terrible", -1},
    {"horrible", -1},
    {"angry", -1},
    {"disappoint", -1},
    {"frustrated", -1},
};

int sentimentWordsCount = sizeof(sentimentWords) / sizeof(sentimentWords[0]);

void toLowerCase(char *text) {
    for (int i = 0; text[i]; i++) {
        text[i] = tolower(text[i]);
    }
}

void analyzeSentiment(const char *text, int *positiveCount, int *negativeCount) {
    char *words[MAX_WORDS];
    char tempText[MAX_TEXT];
    
    strcpy(tempText, text);
    char *token = strtok(tempText, " ,.!?\"'\n");
    int wordIndex = 0;

    while (token != NULL && wordIndex < MAX_WORDS) {
        words[wordIndex++] = token;
        token = strtok(NULL, " ,.!?\"'\n");
    }

    for (int i = 0; i < wordIndex; i++) {
        for (int j = 0; j < sentimentWordsCount; j++) {
            if (strcmp(words[i], sentimentWords[j].word) == 0) {
                if (sentimentWords[j].score > 0) {
                    (*positiveCount)++;
                } else {
                    (*negativeCount)++;
                }
                break;
            }
        }
    }
}

void printSentimentResult(int positiveCount, int negativeCount) {
    printf("Sentiment Analysis Result:\n");
    printf("Positive Words Count: %d\n", positiveCount);
    printf("Negative Words Count: %d\n", negativeCount);
    if (positiveCount > negativeCount) {
        printf("Overall Sentiment: Positive\n");
    } else if (negativeCount > positiveCount) {
        printf("Overall Sentiment: Negative\n");
    } else {
        printf("Overall Sentiment: Neutral\n");
    }
}

int main() {
    char input[MAX_TEXT];
    int positiveCount = 0, negativeCount = 0;

    printf("Welcome to the C Sentiment Analysis Tool!\n");
    printf("Please enter your text for analysis (max 1000 characters):\n");
    
    if (fgets(input, MAX_TEXT, stdin) != NULL) {
        toLowerCase(input);
        analyzeSentiment(input, &positiveCount, &negativeCount);
        printSentimentResult(positiveCount, negativeCount);
    } else {
        printf("Error reading input.\n");
    }

    return 0;
}