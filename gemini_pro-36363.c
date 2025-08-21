//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: Ada Lovelace
// Lady Ada's Most Exquisite Sentiment Analysis Tool

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

// Array of positive words
const char *positiveWords[] = {"happy", "joyful", "merry", "wonderful", "delightful", "lovely",
                                "beautiful", "sweet", "charming", "excellent", "perfect", "magnificent",
                                "glorious", "divine", "heavenly"};

// Array of negative words
const char *negativeWords[] = {"sad", "sorrowful", "unhappy", "miserable", "wretched", "ugly",
                                "disgusting", "horrible", "dreadful", "terrible", "awful", "appalling",
                                "atrocious", "abominable", "despicable"};

// Function to determine the sentiment of a given text
int analyzeSentiment(char *text) {
    // Convert the text to lowercase
    for (int i = 0; i < strlen(text); i++) {
        text[i] = tolower(text[i]);
    }

    // Count the occurrences of positive and negative words
    int positiveCount = 0;
    int negativeCount = 0;
    for (int i = 0; i < strlen(text); i++) {
        for (int j = 0; j < sizeof(positiveWords) / sizeof(char *); j++) {
            if (strstr(text, positiveWords[j]) != NULL) {
                positiveCount++;
            }
        }
        for (int j = 0; j < sizeof(negativeWords) / sizeof(char *); j++) {
            if (strstr(text, negativeWords[j]) != NULL) {
                negativeCount++;
            }
        }
    }

    // Determine the sentiment based on the counts
    if (positiveCount > negativeCount) {
        return 1;  // Positive sentiment
    } else if (negativeCount > positiveCount) {
        return -1;  // Negative sentiment
    } else {
        return 0;  // Neutral sentiment
    }
}

// Main function
int main() {
    // Get the input text from the user
    char text[1024];
    printf("Enter the text you want to analyze: ");
    fgets(text, sizeof(text), stdin);

    // Analyze the sentiment of the text
    int sentiment = analyzeSentiment(text);

    // Print the sentiment
    if (sentiment == 1) {
        printf("The text has a positive sentiment.\n");
    } else if (sentiment == -1) {
        printf("The text has a negative sentiment.\n");
    } else {
        printf("The text has a neutral sentiment.\n");
    }

    return 0;
}