//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: automated
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 256
#define POSITIVE_WORDS 10
#define NEGATIVE_WORDS 10

const char* positiveWords[POSITIVE_WORDS] = {
    "happy", "good", "great", "awesome", "joy", "love", "fantastic", "excellent", "amazing", "wonderful"
};

const char* negativeWords[NEGATIVE_WORDS] = {
    "sad", "bad", "worst", "terrible", "hate", "awful", "horrible", "dreadful", "angry", "disappointing"
};

void toLower(char* str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

int analyzeSentiment(char* line) {
    int score = 0;
    char* word;

    // Tokenize the input line
    word = strtok(line, " \n");
    while (word != NULL) {
        toLower(word);

        // Check if the word is in positiveWords
        for (int i = 0; i < POSITIVE_WORDS; i++) {
            if (strcmp(word, positiveWords[i]) == 0) {
                score++;
                break;
            }
        }
        // Check if the word is in negativeWords
        for (int i = 0; i < NEGATIVE_WORDS; i++) {
            if (strcmp(word, negativeWords[i]) == 0) {
                score--;
                break;
            }
        }
        word = strtok(NULL, " \n");
    }

    return score;
}

void evaluateSentiment(int score) {
    if (score > 0) {
        printf("Sentiment: Positive\n");
    } else if (score < 0) {
        printf("Sentiment: Negative\n");
    } else {
        printf("Sentiment: Neutral\n");
    }
}

int main() {
    char line[MAX_LINE_LENGTH];

    printf("Welcome to the Sentiment Analysis Tool!\n");
    printf("Enter your sentences (Ctrl+D to stop input):\n");

    while (fgets(line, sizeof(line), stdin) != NULL) {
        int sentimentScore = analyzeSentiment(line);
        evaluateSentiment(sentimentScore);
    }

    printf("Thank you for using the Sentiment Analysis Tool!\n");
    return 0;
}