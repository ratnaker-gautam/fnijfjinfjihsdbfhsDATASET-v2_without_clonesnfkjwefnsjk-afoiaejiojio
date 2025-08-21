//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORD_LENGTH 30
#define POSITIVE_WORDS 5
#define NEGATIVE_WORDS 5

const char *positiveWords[POSITIVE_WORDS] = {"happy", "joy", "love", "excellent", "great"};
const char *negativeWords[NEGATIVE_WORDS] = {"sad", "angry", "hate", "terrible", "bad"};

int isPositive(const char *word, int index) {
    if (index < POSITIVE_WORDS) {
        if (strcmp(word, positiveWords[index]) == 0) {
            return 1; // Positive
        }
        return isPositive(word, index + 1);
    }
    return 0; // Not positive
}

int isNegative(const char *word, int index) {
    if (index < NEGATIVE_WORDS) {
        if (strcmp(word, negativeWords[index]) == 0) {
            return 1; // Negative
        }
        return isNegative(word, index + 1);
    }
    return 0; // Not negative
}

void analyzeSentence(const char *sentence, int *positiveCount, int *negativeCount) {
    char *token;
    char *sentenceCopy = strdup(sentence); // Create a mutable copy of the sentence
    token = strtok(sentenceCopy, " ");

    while (token != NULL) {
        if (isPositive(token, 0)) {
            (*positiveCount)++;
        } else if (isNegative(token, 0)) {
            (*negativeCount)++;
        }
        token = strtok(NULL, " ");
    }
    free(sentenceCopy); // Clean up
}

void getSentimentAnalysis(const char *sentence) {
    int positiveCount = 0;
    int negativeCount = 0;
    
    analyzeSentence(sentence, &positiveCount, &negativeCount);

    printf("Sentiment Analysis for: \"%s\"\n", sentence);
    printf("Positive words: %d\n", positiveCount);
    printf("Negative words: %d\n", negativeCount);

    if (positiveCount > negativeCount) {
        printf("Overall Sentiment: Positive\n");
    } else if (negativeCount > positiveCount) {
        printf("Overall Sentiment: Negative\n");
    } else {
        printf("Overall Sentiment: Neutral\n");
    }
}

void getUserInput() {
    char sentence[256];
    printf("Enter a sentence for sentiment analysis (type 'exit' to quit): ");
    fgets(sentence, sizeof(sentence), stdin);
    
    // Remove the newline character from the input
    sentence[strcspn(sentence, "\n")] = 0;

    if (strcmp(sentence, "exit") != 0) {
        getSentimentAnalysis(sentence);
        getUserInput(); // Recursive call for next input
    }
}

int main() {
    printf("Sentiment Analysis Tool\n");
    printf("========================\n");
    getUserInput();
    printf("Exiting the Sentiment Analysis Tool. Goodbye!\n");
    return 0;
}