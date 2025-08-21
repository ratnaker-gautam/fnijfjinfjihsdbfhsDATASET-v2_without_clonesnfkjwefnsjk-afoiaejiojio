//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the sentiment dictionary
typedef struct {
    char *word;
    int sentiment;
} SentimentEntry;

SentimentEntry sentimentDictionary[] = {
    {"good", 1},
    {"bad", -1},
    {"great", 2},
    {"terrible", -2},
    {"amazing", 3},
    {"awful", -3},
    // ...
};

// Calculate the sentiment of a given text
int calculateSentiment(const char *text) {
    int sentiment = 0;

    // Tokenize the text
    char *token = strtok(text, " ");
    while (token != NULL) {
        // Lookup the sentiment of the token in the dictionary
        for (int i = 0; i < sizeof(sentimentDictionary) / sizeof(SentimentEntry); i++) {
            if (strcmp(token, sentimentDictionary[i].word) == 0) {
                sentiment += sentimentDictionary[i].sentiment;
                break;
            }
        }

        // Get the next token
        token = strtok(NULL, " ");
    }

    return sentiment;
}

// Print the sentiment of a given text
void printSentiment(const char *text) {
    int sentiment = calculateSentiment(text);

    if (sentiment > 0) {
        printf("The sentiment of the text is positive (%d).\n", sentiment);
    } else if (sentiment < 0) {
        printf("The sentiment of the text is negative (%d).\n", sentiment);
    } else {
        printf("The sentiment of the text is neutral (0).\n");
    }
}

int main() {
    // Get the input text from the user
    char text[1024];
    printf("Enter the text: ");
    fgets(text, sizeof(text), stdin);

    // Calculate and print the sentiment of the text
    printSentiment(text);

    return 0;
}