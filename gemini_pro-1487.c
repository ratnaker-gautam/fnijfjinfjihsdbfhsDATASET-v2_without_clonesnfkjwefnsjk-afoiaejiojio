//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: scientific
// C Sentiment Analysis Tool Example Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to determine the sentiment of a given text
int sentiment_analysis(char *text) {
    int positive_words = 0;
    int negative_words = 0;

    // Initialize the list of positive and negative words
    char *positive_words_list[] = {"good", "great", "excellent", "superb", "awesome"};
    char *negative_words_list[] = {"bad", "terrible", "horrible", "awful", "dreadful"};

    // Tokenize the text into words
    char *token = strtok(text, " ");
    while (token != NULL) {
        // Check if the token is a positive word
        for (int i = 0; i < 5; i++) {
            if (strcmp(token, positive_words_list[i]) == 0) {
                positive_words++;
                break;
            }
        }

        // Check if the token is a negative word
        for (int i = 0; i < 5; i++) {
            if (strcmp(token, negative_words_list[i]) == 0) {
                negative_words++;
                break;
            }
        }

        // Get the next token
        token = strtok(NULL, " ");
    }

    // Determine the sentiment of the text
    if (positive_words > negative_words) {
        return 1; // Positive
    } else if (negative_words > positive_words) {
        return -1; // Negative
    } else {
        return 0; // Neutral
    }
}

// Main function
int main() {
    // Get the text from the user
    char text[100];
    printf("Enter a text: ");
    fgets(text, 100, stdin);

    // Determine the sentiment of the text
    int sentiment = sentiment_analysis(text);

    // Print the sentiment of the text
    if (sentiment == 1) {
        printf("The sentiment of the text is positive.\n");
    } else if (sentiment == -1) {
        printf("The sentiment of the text is negative.\n");
    } else {
        printf("The sentiment of the text is neutral.\n");
    }

    return 0;
}