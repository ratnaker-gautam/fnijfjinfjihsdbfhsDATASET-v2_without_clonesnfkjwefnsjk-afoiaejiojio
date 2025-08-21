//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1000
#define MAX_WORDS 100
#define MAX_FEELINGS 5

const char *positiveWords[MAX_WORDS] = {
    "good", "great", "happy", "joy", "love", "fantastic", "excellent", "amazing",
    "wonderful", "positive", "fun", "delight", "pleasure", "victory", "success"
};

const char *negativeWords[MAX_WORDS] = {
    "bad", "sad", "angry", "hate", "horrible", "awful", "terrible", "disappointing",
    "failure", "negative", "sorrow", "miserable", "pain", "loss", "stress"
};

typedef struct {
    int positiveCount;
    int negativeCount;
} SentimentScores;

void analyzeSentiment(const char *text, SentimentScores *scores);
void printResults(const SentimentScores *scores);

int main() {
    char input[MAX_LENGTH];
    SentimentScores scores = {0, 0};

    printf("Welcome to the C Sentiment Analysis Tool!\n");
    printf("Enter text (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_LENGTH, stdin);

        // Remove newline character
        input[strcspn(input, "\n")] = 0;

        // Check for exit condition
        if (strcmp(input, "exit") == 0) {
            printf("Thank you for using the Sentiment Analysis Tool. Goodbye!\n");
            break;
        }

        analyzeSentiment(input, &scores);
        printResults(&scores);

        // Reset scores for the next input
        scores.positiveCount = 0;
        scores.negativeCount = 0;
    }

    return 0;
}

void analyzeSentiment(const char *text, SentimentScores *scores) {
    char *word;
    char *textCopy = strdup(text); // Create a modifiable copy of text
    const char delim[] = " ,.-!?";

    // Tokenize the input text
    word = strtok(textCopy, delim);
    while (word != NULL) {
        for (int i = 0; i < MAX_WORDS; i++) {
            if (i < MAX_WORDS && strcmp(word, positiveWords[i]) == 0) {
                scores->positiveCount++;
                break;
            }
            if (i < MAX_WORDS && strcmp(word, negativeWords[i]) == 0) {
                scores->negativeCount++;
                break;
            }
        }
        word = strtok(NULL, delim);
    }

    free(textCopy); // Release memory
}

void printResults(const SentimentScores *scores) {
    printf("\nSentiment Analysis Results:\n");
    printf("Positive words count: %d\n", scores->positiveCount);
    printf("Negative words count: %d\n", scores->negativeCount);

    if (scores->positiveCount > scores->negativeCount) {
        printf("Overall Sentiment: Positive 🎉\n\n");
    } else if (scores->negativeCount > scores->positiveCount) {
        printf("Overall Sentiment: Negative ☹️\n\n");
    } else {
        printf("Overall Sentiment: Neutral 😐\n\n");
    }
}