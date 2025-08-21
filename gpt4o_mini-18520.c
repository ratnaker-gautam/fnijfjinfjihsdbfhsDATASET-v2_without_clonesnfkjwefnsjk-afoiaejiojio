//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_TEXT_LENGTH 500
#define MAX_POSITIVE_WORDS 20
#define MAX_NEGATIVE_WORDS 20

char *positiveWords[MAX_POSITIVE_WORDS] = {
    "happy", "joy", "love", "excellent", "great",
    "fantastic", "wonderful", "amazing", "awesome",
    "success", "fun", "bright", "cheerful", "positive",
    "delight", "fabulous", "beautiful", "inspiring", "victory"
};

char *negativeWords[MAX_NEGATIVE_WORDS] = {
    "sad", "hate", "poor", "terrible", "awful",
    "bad", "dreadful", "horrible", "miserable",
    "failure", "scary", "unpleasant", "dark", "depressing",
    "ugly", "gloomy", "painful", "loser", "sorrow"
};

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int isWordInList(char *word, char *wordList[], int listSize) {
    for (int i = 0; i < listSize; i++) {
        if (strcmp(word, wordList[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

void analyzeSentiment(char *text) {
    char *word = strtok(text, " \n");
    int positiveScore = 0;
    int negativeScore = 0;

    while (word != NULL) {
        toLowerCase(word);

        if (isWordInList(word, positiveWords, MAX_POSITIVE_WORDS)) {
            positiveScore++;
        } else if (isWordInList(word, negativeWords, MAX_NEGATIVE_WORDS)) {
            negativeScore++;
        }
        word = strtok(NULL, " \n");
    }

    printf("\nSentiment Analysis Result:\n");
    printf("----------------------------\n");
    printf("Positive Words: %d\n", positiveScore);
    printf("Negative Words: %d\n", negativeScore);
    if (positiveScore > negativeScore) {
        printf("Overall Sentiment: Positive!\n");
    } else if (negativeScore > positiveScore) {
        printf("Overall Sentiment: Negative!\n");
    } else {
        printf("Overall Sentiment: Neutral!\n");
    }
}

int main() {
    char text[MAX_TEXT_LENGTH];

    printf("Welcome to the Imaginative Sentiment Analysis Tool!\n");
    printf("Please enter your text (up to 500 characters, end with ENTER):\n");

    if (fgets(text, sizeof(text), stdin) != NULL) {
        analyzeSentiment(text);
    } else {
        printf("Error reading input!\n");
    }

    return 0;
}