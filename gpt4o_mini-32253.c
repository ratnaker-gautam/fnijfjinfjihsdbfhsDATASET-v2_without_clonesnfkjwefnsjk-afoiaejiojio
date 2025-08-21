//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: energetic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_TEXT_LENGTH 1000
#define MAX_KEYWORDS 100

// Function to count the occurrence of positive and negative keywords in the given text
void analyzeSentiment(const char *text, const char *positiveKeywords[], int posCount, 
                      const char *negativeKeywords[], int negCount) {
    int positiveScore = 0;
    int negativeScore = 0;
    char *token, *textCopy = strdup(text);
    
    // Tokenize the input text into words
    token = strtok(textCopy, " ,.!?;:");
    while (token != NULL) {
        for (int i = 0; i < posCount; i++) {
            if (strcasecmp(token, positiveKeywords[i]) == 0) {
                positiveScore++;
                break; // Break to avoid double counting the same word
            }
        }

        for (int i = 0; i < negCount; i++) {
            if (strcasecmp(token, negativeKeywords[i]) == 0) {
                negativeScore++;
                break; // Break to avoid double counting the same word
            }
        }

        token = strtok(NULL, " ,.!?;:");
    }

    free(textCopy); // Clean up the allocated memory

    // Print sentiment results
    printf("\n--- Sentiment Analysis Results ---\n");
    printf("Positive Keywords Count: %d\n", positiveScore);
    printf("Negative Keywords Count: %d\n", negativeScore);
    
    // Determine overall sentiment
    if (positiveScore > negativeScore) {
        printf("Overall Sentiment: Positive! 🎉\n");
    } else if (negativeScore > positiveScore) {
        printf("Overall Sentiment: Negative... 😔\n");
    } else {
        printf("Overall Sentiment: Neutral! 😊\n");
    }
}

int main() {
    // Sample positive and negative keywords
    const char *positiveKeywords[MAX_KEYWORDS] = {"happy", "joy", "love", "excellent", "great", "fantastic", "amazing", "wonderful", "awesome", "positive"};
    const char *negativeKeywords[MAX_KEYWORDS] = {"sad", "hate", "terrible", "bad", "awful", "horrible", "worst", "disappointing", "negative", "angry"};

    char text[MAX_TEXT_LENGTH];

    printf("Welcome to the Energetic Sentiment Analyzer! 🚀\n");
    printf("Please input your text (max %d characters): ", MAX_TEXT_LENGTH - 1);
    
    // Get user input
    if (fgets(text, sizeof(text), stdin) == NULL) {
        printf("Input error! Please try again.\n");
        return 1;
    }

    // Remove the newline character from fgets
    text[strcspn(text, "\n")] = 0;

    // Analyze the sentiment of the provided text
    analyzeSentiment(text, positiveKeywords, sizeof(positiveKeywords)/sizeof(positiveKeywords[0]), 
                     negativeKeywords, sizeof(negativeKeywords)/sizeof(negativeKeywords[0]));
    
    printf("Thank you for using the Energetic Sentiment Analyzer! 🙌\n");
    return 0;
}