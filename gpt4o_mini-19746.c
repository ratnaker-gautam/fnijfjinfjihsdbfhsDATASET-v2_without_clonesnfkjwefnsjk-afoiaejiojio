//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1024
#define MAX_KEYWORDS 50

// Lists of positive and negative keywords
const char *positive_keywords[MAX_KEYWORDS] = {
    "good", "great", "happy", "joy", "love", "excellent", "fantastic",
    "amazing", "wonderful", "positive", "success", "smile", "wonder",
    "friend", "cheerful", "amusing", "brilliant", "delight", "bliss",
    "hope", "victory"
};

const char *negative_keywords[MAX_KEYWORDS] = {
    "bad", "terrible", "sad", "hate", "horrible", "awful", "worst",
    "disappointing", "angry", "mad", "failure", "loss", "cry", "pain",
    "sorrow", "gloom", "suffer", "frustrated", "miserable", "displeasure",
    "despair"
};

int count_keywords(const char *text, const char *keywords[], int num_keywords) {
    int count = 0;
    char *token;
    char *text_copy = strdup(text);
    token = strtok(text_copy, " ,.!?;:\n");

    while (token != NULL) {
        for (int i = 0; i < num_keywords; i++) {
            if (strcasecmp(token, keywords[i]) == 0) {
                count++;
                break; // Break to avoid counting the same word multiple times
            }
        }
        token = strtok(NULL, " ,.!?;:\n");
    }
    free(text_copy); // Clean up dynamically allocated memory
    return count;
}

void analyze_sentiment(const char *text) {
    int positive_count = count_keywords(text, positive_keywords, sizeof(positive_keywords) / sizeof(positive_keywords[0]));
    int negative_count = count_keywords(text, negative_keywords, sizeof(negative_keywords) / sizeof(negative_keywords[0]));

    if (positive_count > negative_count) {
        printf("Overall Sentiment: Positive\n");
    } else if (negative_count > positive_count) {
        printf("Overall Sentiment: Negative\n");
    } else {
        printf("Overall Sentiment: Neutral\n");
    }

    printf("Positive Keywords Count: %d\n", positive_count);
    printf("Negative Keywords Count: %d\n", negative_count);
}

int main() {
    char text[MAX_TEXT_LENGTH];

    printf("Enter the text for sentiment analysis:\n");
    if (fgets(text, sizeof(text), stdin) != NULL) {
        // Remove newline character from the end of the string, if present
        text[strcspn(text, "\n")] = 0;

        analyze_sentiment(text);
    } else {
        printf("Error reading input.\n");
    }

    return 0;
}