//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_REVIEW_LENGTH 256
#define MAX_REVIEWS 100
#define MAX_KEYWORDS 50
#define MAX_WORD_LENGTH 20

// Structure to hold review and its associated keyword frequencies
typedef struct {
    char review[MAX_REVIEW_LENGTH];
    int keyword_count[MAX_KEYWORDS];
} ReviewData;

// Function to normalize a string to lowercase
void normalize_string(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to count the frequency of keywords in the reviews
void keyword_frequency(ReviewData reviews[], int review_count, char *keywords[], int keyword_count) {
    for (int i = 0; i < review_count; i++) {
        char *token = strtok(reviews[i].review, " ");
        while (token != NULL) {
            normalize_string(token);
            for (int j = 0; j < keyword_count; j++) {
                if (strcmp(token, keywords[j]) == 0) {
                    reviews[i].keyword_count[j]++;
                }
            }
            token = strtok(NULL, " ");
        }
    }
}

// Function to analyze sentiment based on hardcoded positive and negative words
void analyze_sentiment(ReviewData reviews[], int review_count) {
    char *positive_words[] = {"good", "great", "excellent", "love", "fantastic", "amazing"};
    char *negative_words[] = {"bad", "terrible", "awful", "hate", "worst", "disappointing"};

    for (int i = 0; i < review_count; i++) {
        int score = 0;
        char *token = strtok(reviews[i].review, " ");
        while (token != NULL) {
            normalize_string(token);

            for (int j = 0; j < sizeof(positive_words) / sizeof(positive_words[0]); j++) {
                if (strcmp(token, positive_words[j]) == 0) {
                    score++;
                }
            }
            for (int j = 0; j < sizeof(negative_words) / sizeof(negative_words[0]); j++) {
                if (strcmp(token, negative_words[j]) == 0) {
                    score--;
                }
            }
            token = strtok(NULL, " ");
        }

        if (score > 0) {
            printf("Review %d: Positive sentiment\n", i + 1);
        } else if (score < 0) {
            printf("Review %d: Negative sentiment\n", i + 1);
        } else {
            printf("Review %d: Neutral sentiment\n", i + 1);
        }
    }
}

// Main function for data mining reviews
int main() {
    ReviewData reviews[MAX_REVIEWS];
    int review_count = 0;

    // Fake reviews dataset
    strcpy(reviews[0].review, "I love this product! It is fantastic and great.");
    strcpy(reviews[1].review, "This is the worst experience I've ever had.");
    strcpy(reviews[2].review, "Good quality, amazing service!");
    strcpy(reviews[3].review, "Terrible product, very disappointing.");
    strcpy(reviews[4].review, "I really enjoyed this. It was good and excellent!");

    review_count = 5; // Number of reviews

    // Keywords to search for
    char *keywords[MAX_KEYWORDS] = {"love", "good", "great", "fantastic", "bad", "terrible"};
    int keyword_count = 6; // Number of keywords

    // Initialize keyword counts
    for (int i = 0; i < review_count; i++) {
        memset(reviews[i].keyword_count, 0, sizeof(reviews[i].keyword_count));
    }

    // Analyze keyword frequency
    keyword_frequency(reviews, review_count, keywords, keyword_count);

    // Display keyword frequency results
    printf("Keyword Frequencies:\n");
    for (int i = 0; i < keyword_count; i++) {
        printf("Keyword '%s': ", keywords[i]);
        for (int j = 0; j < review_count; j++) {
            printf("%d ", reviews[j].keyword_count[i]);
        }
        printf("\n");
    }

    // Analyze sentiment of reviews
    printf("\nSentiment Analysis:\n");
    analyze_sentiment(reviews, review_count);

    return 0;
}