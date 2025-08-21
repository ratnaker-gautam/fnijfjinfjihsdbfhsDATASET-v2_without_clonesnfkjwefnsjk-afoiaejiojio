//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: random
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_SENTENCES 100
#define MAX_LENGTH 256
#define POSITIVE_WORDS 5
#define NEGATIVE_WORDS 5

// Sample positive and negative words
const char *positiveWords[POSITIVE_WORDS] = {
    "happy", "great", "fantastic", "awesome", "excellent"
};

const char *negativeWords[NEGATIVE_WORDS] = {
    "sad", "bad", "terrible", "awful", "horrible"
};

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char) str[i]);
    }
}

// Function to analyze sentiment
int analyzeSentiment(const char *sentence) {
    char sentenceCopy[MAX_LENGTH];
    int score = 0;

    // Make a copy and convert to lowercase for analysis
    strncpy(sentenceCopy, sentence, MAX_LENGTH);
    toLowerCase(sentenceCopy);

    // Count positive words
    for (int i = 0; i < POSITIVE_WORDS; i++) {
        if (strstr(sentenceCopy, positiveWords[i]) != NULL) {
            score++;
        }
    }

    // Count negative words
    for (int i = 0; i < NEGATIVE_WORDS; i++) {
        if (strstr(sentenceCopy, negativeWords[i]) != NULL) {
            score--;
        }
    }

    return score;
}

void displaySentiment(int score) {
    if (score > 0) {
        printf("Sentiment: Positive (%d)\n", score);
    } else if (score < 0) {
        printf("Sentiment: Negative (%d)\n", score);
    } else {
        printf("Sentiment: Neutral (0)\n");
    }
}

int main() {
    char sentences[MAX_SENTENCES][MAX_LENGTH];
    int sentenceCount = 0;

    printf("Enter sentences for sentiment analysis (enter 'exit' to stop):\n");

    // Read sentences
    while (sentenceCount < MAX_SENTENCES) {
        printf("Sentence %d: ", sentenceCount + 1);
        fgets(sentences[sentenceCount], MAX_LENGTH, stdin);

        // Remove newline character from fgets
        size_t len = strlen(sentences[sentenceCount]);
        if (len > 0 && sentences[sentenceCount][len - 1] == '\n') {
            sentences[sentenceCount][len - 1] = '\0';
        }

        // Check for exit command
        if (strcmp(sentences[sentenceCount], "exit") == 0) {
            break;
        }

        // Analyze sentiment for the current sentence
        int sentimentScore = analyzeSentiment(sentences[sentenceCount]);
        displaySentiment(sentimentScore);
        
        sentenceCount++;
    }

    printf("\nTotal sentences analyzed: %d\n", sentenceCount);
    return 0;
}