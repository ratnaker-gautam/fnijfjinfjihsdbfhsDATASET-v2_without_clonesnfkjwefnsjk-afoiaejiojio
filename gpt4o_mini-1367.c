//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: interoperable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LENGTH 1024
#define POSITIVE_WORDS 10
#define NEGATIVE_WORDS 10

const char *positive_keywords[POSITIVE_WORDS] = {
    "happy", "joy", "love", "excellent", "good", 
    "great", "fantastic", "wonderful", "awesome", "amazing"
};

const char *negative_keywords[NEGATIVE_WORDS] = {
    "sad", "hate", "terrible", "bad", "awful", 
    "horrible", "worst", "dismal", "poor", "grim"
};

int is_keyword(const char *word, const char *keywords[], int size) {
    for (int i = 0; i < size; i++) {
        if (strcmp(word, keywords[i]) == 0) {
            return 1; // Found keyword
        }
    }
    return 0; // Not a keyword
}

void analyze_sentiment(const char *input_text) {
    char *token;
    char text[MAX_LENGTH];
    int positive_count = 0;
    int negative_count = 0;

    strncpy(text, input_text, MAX_LENGTH);
    token = strtok(text, " ,.-\n"); // Tokenize input text
    
    while (token != NULL) {
        // Convert token to lowercase for case insensitive comparison
        for (char *p = token; *p; ++p) *p = tolower(*p);

        if (is_keyword(token, positive_keywords, POSITIVE_WORDS)) {
            positive_count++;
        } else if (is_keyword(token, negative_keywords, NEGATIVE_WORDS)) {
            negative_count++;
        }
        token = strtok(NULL, " ,.-\n");
    }

    printf("Sentiment Analysis Results:\n");
    printf("Positive words: %d\n", positive_count);
    printf("Negative words: %d\n", negative_count);
    
    if (positive_count > negative_count) {
        printf("Overall sentiment: Positive\n");
    } else if (negative_count > positive_count) {
        printf("Overall sentiment: Negative\n");
    } else {
        printf("Overall sentiment: Neutral\n");
    }
}

int main() {
    char input_text[MAX_LENGTH];
    
    printf("Enter the text for sentiment analysis:\n");
    fgets(input_text, sizeof(input_text), stdin); // Read input text
    
    // Remove newline character from input
    input_text[strcspn(input_text, "\n")] = 0;

    analyze_sentiment(input_text);
    
    return 0;
}