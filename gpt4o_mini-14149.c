//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER 1024
#define MAX_WORD_LEN 50
#define MAX_WORDS 1000

// Structure to hold the sentiment word and its associated score
typedef struct {
    char word[MAX_WORD_LEN];
    int score;
} SentimentWord;

// Function prototypes
void to_lowercase(char *str);
void load_sentiment_words(SentimentWord *sentimentWords, int *count);
int analyze_sentiment(const char *text, SentimentWord *sentimentWords, int count);
void print_sentiment_result(int score);

int main() {
    char text[MAX_BUFFER];
    SentimentWord sentimentWords[MAX_WORDS];
    int count = 0;

    load_sentiment_words(sentimentWords, &count);

    printf("Enter text for sentiment analysis:\n");
    fgets(text, MAX_BUFFER, stdin);
    text[strcspn(text, "\n")] = 0; // Remove newline character

    int sentimentScore = analyze_sentiment(text, sentimentWords, count);
    print_sentiment_result(sentimentScore);

    return 0;
}

// Convert a string to lowercase
void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Load sentiment words from a predefined list
void load_sentiment_words(SentimentWord *sentimentWords, int *count) {
    // Sample sentiment words (for demonstration purposes)
    const char *sampleWords[][2] = {
        {"happy", 2},
        {"joy", 3},
        {"great", 2},
        {"sad", -2},
        {"angry", -3},
        {"bad", -2},
        {"love", 3},
        {"hate", -3},
        {"excited", 3},
        {"bored", -1}
    };

    for (int i = 0; i < 10; i++) {
        strcpy(sentimentWords[i].word, sampleWords[i][0]);
        sentimentWords[i].score = atoi(sampleWords[i][1]);
    }

    *count = 10; // Set the count of sentiment words
}

// Analyze sentiment in the given text
int analyze_sentiment(const char *text, SentimentWord *sentimentWords, int count) {
    char *token;
    char tempText[MAX_BUFFER];
    int totalScore = 0;

    strcpy(tempText, text); // Copy the text to manipulate it
    token = strtok(tempText, " "); // Tokenize the text by spaces

    while (token != NULL) {
        to_lowercase(token); // Convert token to lowercase

        // Check if token matches any sentiment word
        for (int i = 0; i < count; i++) {
            if (strcmp(token, sentimentWords[i].word) == 0) {
                totalScore += sentimentWords[i].score; // Update score
                break; // No need to check further
            }
        }
        token = strtok(NULL, " "); // Move to the next token
    }

    return totalScore; // Return the total sentiment score
}

// Print the sentiment analysis result
void print_sentiment_result(int score) {
    if (score > 0) {
        printf("Positive sentiment detected! Score: %d\n", score);
    } else if (score < 0) {
        printf("Negative sentiment detected! Score: %d\n", score);
    } else {
        printf("Neutral sentiment detected. Score: %d\n", score);
    }
}