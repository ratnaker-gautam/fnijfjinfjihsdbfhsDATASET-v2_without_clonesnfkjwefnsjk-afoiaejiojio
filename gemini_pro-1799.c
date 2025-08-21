//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the sentiment dictionary
const char *positive_words[] = {
    "amazing", "awesome", "brilliant", "cool", "excellent",
    "fantastic", "great", "incredible", "lovely", "marvelous",
    "nice", "outstanding", "perfect", "splendid", "superb",
    "terrific", "wonderful"
};

const char *negative_words[] = {
    "awful", "bad", "boring", "dreadful", "horrible",
    "lousy", "nasty", "poor", "terrible", "unpleasant",
    "unimpressive", "weak", "worthless"
};

// Calculate the sentiment of a given text
int calculate_sentiment(const char *text) {
    // Initialize the sentiment score
    int sentiment = 0;

    // Tokenize the text
    char *token = strtok((char *)text, " ");

    // Iterate over the tokens
    while (token) {
        // Check if the token is a positive word
        for (int i = 0; i < sizeof(positive_words) / sizeof(char *); i++) {
            if (strcmp(token, positive_words[i]) == 0) {
                sentiment++;
                break;
            }
        }

        // Check if the token is a negative word
        for (int i = 0; i < sizeof(negative_words) / sizeof(char *); i++) {
            if (strcmp(token, negative_words[i]) == 0) {
                sentiment--;
                break;
            }
        }

        // Get the next token
        token = strtok(NULL, " ");
    }

    // Return the sentiment score
    return sentiment;
}

int main() {
    // Get the input text
    char text[1024];
    printf("Enter the text to analyze: ");
    fgets(text, sizeof(text), stdin);

    // Calculate the sentiment of the text
    int sentiment = calculate_sentiment(text);

    // Print the sentiment score
    printf("The sentiment score is: %d\n", sentiment);

    // Check if the sentiment is positive or negative
    if (sentiment > 0) {
        printf("The text has a positive sentiment.\n");
    } else if (sentiment < 0) {
        printf("The text has a negative sentiment.\n");
    } else {
        printf("The text has a neutral sentiment.\n");
    }

    return 0;
}