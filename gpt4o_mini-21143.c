//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 512
#define MAX_WORDS 100
#define MAX_POSITIVE_WORDS 100
#define MAX_NEGATIVE_WORDS 100

// Function to load words from a file into an array
int load_words(const char *filename, char words[MAX_WORDS][MAX_LINE_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error opening file: %s\n", filename);
        return 0;
    }

    int count = 0;
    while (fgets(words[count], MAX_LINE_LENGTH, file) && count < MAX_WORDS) {
        words[count][strcspn(words[count], "\n")] = '\0'; // Remove newline character
        count++;
    }
    fclose(file);
    return count;
}

// Function to perform sentiment analysis on a given text
int analyze_sentiment(const char *text, char positive[MAX_POSITIVE_WORDS][MAX_LINE_LENGTH], int pos_count,
                      char negative[MAX_NEGATIVE_WORDS][MAX_LINE_LENGTH], int neg_count) {
    int sentiment_score = 0;
    char *token = strtok(text, " ");

    while (token != NULL) {
        for (int i = 0; i < pos_count; i++) {
            if (strcasecmp(token, positive[i]) == 0) {
                sentiment_score++;
                break;
            }
        }

        for (int i = 0; i < neg_count; i++) {
            if (strcasecmp(token, negative[i]) == 0) {
                sentiment_score--;
                break;
            }
        }
        token = strtok(NULL, " ");
    }

    return sentiment_score;
}

// Function to print sentiment result
void print_result(int score) {
    if (score > 0) {
        printf("Positive Sentiment! Score: %d\n", score);
    } else if (score < 0) {
        printf("Negative Sentiment! Score: %d\n", score);
    } else {
        printf("Neutral Sentiment! Score: %d\n", score);
    }
}

int main() {
    char positive_words[MAX_POSITIVE_WORDS][MAX_LINE_LENGTH];
    char negative_words[MAX_NEGATIVE_WORDS][MAX_LINE_LENGTH];

    // Load positive and negative words
    int pos_count = load_words("positive-words.txt", positive_words);
    int neg_count = load_words("negative-words.txt", negative_words);

    if (pos_count == 0) {
        printf("No positive words loaded. Exiting...\n");
        return EXIT_FAILURE;
    }
    if (neg_count == 0) {
        printf("No negative words loaded. Exiting...\n");
        return EXIT_FAILURE;
    }

    char input_text[MAX_LINE_LENGTH];
    
    printf("Enter text for sentiment analysis:\n");
    if (fgets(input_text, MAX_LINE_LENGTH, stdin) != NULL) {
        input_text[strcspn(input_text, "\n")] = 0; // Remove newline character
        int sentiment_score = analyze_sentiment(input_text, positive_words, pos_count, negative_words, neg_count);
        print_result(sentiment_score);
    } else {
        printf("Error reading input. Exiting...\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}