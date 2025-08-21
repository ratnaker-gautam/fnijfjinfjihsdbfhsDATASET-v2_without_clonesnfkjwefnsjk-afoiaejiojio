//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT 512
#define POSITIVE_KEYWORDS 5
#define NEGATIVE_KEYWORDS 5

const char *positive_keywords[POSITIVE_KEYWORDS] = {"happy", "great", "good", "love", "wonderful"};
const char *negative_keywords[NEGATIVE_KEYWORDS] = {"sad", "terrible", "bad", "hate", "awful"};

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int analyze_sentiment(const char *input) {
    char buffer[MAX_INPUT];
    strcpy(buffer, input);
    to_lowercase(buffer);
    
    int positive_count = 0;
    int negative_count = 0;

    char *word = strtok(buffer, " ");
    while (word != NULL) {
        for (int i = 0; i < POSITIVE_KEYWORDS; i++) {
            if (strcmp(word, positive_keywords[i]) == 0) {
                positive_count++;
            }
        }
        for (int i = 0; i < NEGATIVE_KEYWORDS; i++) {
            if (strcmp(word, negative_keywords[i]) == 0) {
                negative_count++;
            }
        }
        word = strtok(NULL, " ");
    }

    if (positive_count > negative_count) {
        return 1; // Positive sentiment
    } else if (negative_count > positive_count) {
        return -1; // Negative sentiment
    } else {
        return 0; // Neutral sentiment
    }
}

void display_sentiment(int sentiment) {
    switch (sentiment) {
        case 1:
            printf("The sentiment is positive!\n");
            break;
        case -1:
            printf("The sentiment is negative!\n");
            break;
        default:
            printf("The sentiment is neutral.\n");
            break;
    }
}

int main() {
    char input[MAX_INPUT];

    printf("Welcome to the Sentiment Analysis Tool!\n");
    printf("Please enter your text (max %d characters):\n", MAX_INPUT - 1);
    
    if (fgets(input, sizeof(input), stdin) == NULL) {
        fprintf(stderr, "Error reading input.\n");
        return EXIT_FAILURE;
    }

    // Remove newline character if present
    input[strcspn(input, "\n")] = '\0';

    int sentiment = analyze_sentiment(input);
    display_sentiment(sentiment);

    return 0;
}