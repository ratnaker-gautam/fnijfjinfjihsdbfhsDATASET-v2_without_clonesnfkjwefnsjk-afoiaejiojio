//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_LENGTH 256

// Structure to hold positive and negative words
typedef struct {
    char *positive[MAX_WORDS];
    char *negative[MAX_WORDS];
    int pos_count;
    int neg_count;
} SentimentWords;

// Function to initialize the sentiment words
void initialize_sentiment(SentimentWords *sentiment) {
    sentiment->pos_count = 0;
    sentiment->neg_count = 0;

    // Adding positive words
    sentiment->positive[sentiment->pos_count++] = "good";
    sentiment->positive[sentiment->pos_count++] = "great";
    sentiment->positive[sentiment->pos_count++] = "happy";
    sentiment->positive[sentiment->pos_count++] = "wonderful";
    sentiment->positive[sentiment->pos_count++] = "awesome";

    // Adding negative words
    sentiment->negative[sentiment->neg_count++] = "bad";
    sentiment->negative[sentiment->neg_count++] = "sad";
    sentiment->negative[sentiment->neg_count++] = "terrible";
    sentiment->negative[sentiment->neg_count++] = "awful";
    sentiment->negative[sentiment->neg_count++] = "horrible";
}

// Function to analyze sentiment of a sentence
int analyze_sentiment(SentimentWords *sentiment, const char *sentence) {
    int score = 0;
    char *token;
    char *sentence_copy = strdup(sentence); // Copy sentence for tokenization

    // Tokenize the sentence
    token = strtok(sentence_copy, " ");
    while (token != NULL) {
        int found = 0;
        // Check for positive words
        for (int i = 0; i < sentiment->pos_count; i++) {
            if (strcmp(token, sentiment->positive[i]) == 0) {
                score++;
                found = 1;
                break;
            }
        }
        // Check for negative words
        if (!found) {
            for (int i = 0; i < sentiment->neg_count; i++) {
                if (strcmp(token, sentiment->negative[i]) == 0) {
                    score--;
                    found = 1;
                    break;
                }
            }
        }
        token = strtok(NULL, " ");
    }

    free(sentence_copy);
    return score;
}

// Function to print sentiment result
void print_sentiment_result(int score) {
    if (score > 0) {
        printf("Overall Sentiment: Positive (Score: %d)\n", score);
    } else if (score < 0) {
        printf("Overall Sentiment: Negative (Score: %d)\n", score);
    } else {
        printf("Overall Sentiment: Neutral (Score: %d)\n", score);
    }
}

int main() {
    SentimentWords sentiment;
    initialize_sentiment(&sentiment);

    char input[MAX_LENGTH];

    printf("Welcome to the Sentiment Analysis Tool!\n");
    printf("Enter a sentence to analyze (or type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(input, sizeof(input), stdin);

        // Remove newline character if present
        input[strcspn(input, "\n")] = 0;

        // Check for exit condition
        if (strcmp(input, "exit") == 0) {
            break;
        }

        // Analyze sentiment and print results
        int score = analyze_sentiment(&sentiment, input);
        print_sentiment_result(score);
    }

    printf("Thank you for using the Sentiment Analysis Tool!\n");
    return 0;
}