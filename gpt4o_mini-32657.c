//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: synchronous
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_TEXT_LENGTH 1000
#define MAX_KEYWORDS 100

typedef struct {
    char word[30];
    int sentiment; // 1 for positive, -1 for negative
} Keyword;

// Function to initialize keywords
void initialize_keywords(Keyword *keywords, int *count) {
    // Define some positive and negative keywords
    char *positive_words[] = {
        "happy", "good", "great", "excellent", "wonderful", "love", "joy", "pleased", "fantastic", "amazing"
    };
    char *negative_words[] = {
        "sad", "bad", "terrible", "horrible", "hate", "angry", "displeased", "awful", "worst", "boring"
    };

    *count = 0;

    for (int i = 0; i < sizeof(positive_words) / sizeof(positive_words[0]); i++) {
        strcpy(keywords[*count].word, positive_words[i]);
        keywords[*count].sentiment = 1; // Positive sentiment
        (*count)++;
    }

    for (int i = 0; i < sizeof(negative_words) / sizeof(negative_words[0]); i++) {
        strcpy(keywords[*count].word, negative_words[i]);
        keywords[*count].sentiment = -1; // Negative sentiment
        (*count)++;
    }
}

// Function to analyze sentiment
int analyze_sentiment(const char *text, Keyword *keywords, int count) {
    int score = 0;
    char *token = strtok((char *)text, " .,!?;\n");

    while (token != NULL) {
        for (int i = 0; i < count; i++) {
            if (strcmp(token, keywords[i].word) == 0) {
                score += keywords[i].sentiment;
                break; // Move to the next word in the text
            }
        }
        token = strtok(NULL, " .,!?;\n");
    }
    return score;
}

// Function to display the final sentiment result
void display_result(int score) {
    if (score > 0) {
        printf("Sentiment: Positive (Score: %d)\n", score);
    } else if (score < 0) {
        printf("Sentiment: Negative (Score: %d)\n", score);
    } else {
        printf("Sentiment: Neutral (Score: %d)\n", score);
    }
}

int main() {
    char text[MAX_TEXT_LENGTH];
    Keyword keywords[MAX_KEYWORDS];
    int keyword_count;

    // Initialize the keywords for sentiment analysis
    initialize_keywords(keywords, &keyword_count);

    // Get input from the user
    printf("Enter a sentence to analyze sentiment:\n");
    fgets(text, MAX_TEXT_LENGTH, stdin);

    // Analyze the sentiment
    int sentiment_score = analyze_sentiment(text, keywords, keyword_count);

    // Display the result
    display_result(sentiment_score);

    return 0;
}