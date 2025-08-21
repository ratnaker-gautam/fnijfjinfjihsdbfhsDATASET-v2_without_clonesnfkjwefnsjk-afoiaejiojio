//MISTRAL-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Custom sentiment score array
const int sentiment_scores[26] = { 0, 2, 1, 3, 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, 1, 3 };

// Function to calculate sentiment score of a given word
int calculate_sentiment_score(char word) {
    int index = word - 'a';
    if (index < 0 || index > 25) return 0;
    return sentiment_scores[index];
}

// Function to preprocess text by converting to lowercase and removing punctuation
void preprocess_text(char *text) {
    int len = strlen(text);
    int i, j;

    for (i = 0; i < len; i++) {
        text[i] = tolower(text[i]);
        if (!isalpha(text[i])) {
            for (j = i; j < len && isalpha(text[j]); j++) {
                text[j] = text[j + 1];
            }
            len--;
            i--;
        }
    }
}

// Function to analyze sentiment of a given text
int analyze_sentiment(char *text) {
    int sentiment_sum = 0;
    int len = strlen(text);
    int i;

    preprocess_text(text);

    for (i = 0; i < len; i++) {
        sentiment_sum += calculate_sentiment_score(text[i]);
    }

    return sentiment_sum;
}

// Main function
int main(void) {
    char text[100];
    int sentiment_score;

    printf("Enter text to analyze sentiment: ");
    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = '\0';

    sentiment_score = analyze_sentiment(text);

    if (sentiment_score > 0) {
        printf("This text expresses positive sentiment.\n");
    } else if (sentiment_score < 0) {
        printf("This text expresses negative sentiment.\n");
    } else {
        printf("This text is neutral.\n");
    }

    return 0;
}