//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: cheerful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

// Declare positive and negative word lists
const char *positiveWords[] = {
    "happy", "joy", "love", "beautiful", "wonderful", 
    "excited", "fantastic", "amazing", "great", "awesome", NULL
};

const char *negativeWords[] = {
    "sad", "hate", "bad", "terrible", "horrible", 
    "awful", "worst", "angry", "disgusting", "sorrow", NULL
};

// Function prototype
void analyzeSentiment(const char *input);
void toLowerCase(char *str);

int main() {
    char input[256];

    printf("Welcome to the Cheerful Sentiment Analysis Tool!\n");
    printf("Please enter a sentence to analyze sentiment (max 255 characters):\n");

    // Get user input
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // Remove trailing newline

    // Call the sentiment analysis function
    analyzeSentiment(input);

    printf("Thank you for using the Cheerful Sentiment Analysis Tool! Have a great day!\n");

    return 0;
}

void analyzeSentiment(const char *input) {
    char temp[256];
    strcpy(temp, input);
    toLowerCase(temp); // Convert input to lowercase for analysis

    int positiveCount = 0;
    int negativeCount = 0;

    // Tokenize the input string to find words
    char *word = strtok(temp, " ");
    while (word != NULL) {
        // Check if the word is in positiveWords
        for (int i = 0; positiveWords[i] != NULL; i++) {
            if (strcmp(word, positiveWords[i]) == 0) {
                positiveCount++;
                break;
            }
        }
        // Check if the word is in negativeWords
        for (int j = 0; negativeWords[j] != NULL; j++) {
            if (strcmp(word, negativeWords[j]) == 0) {
                negativeCount++;
                break;
            }
        }
        word = strtok(NULL, " "); // Move to next word
    }

    // Display results
    printf("Analysis Results:\n");
    printf("Positive Words Count: %d\n", positiveCount);
    printf("Negative Words Count: %d\n", negativeCount);

    // Determine overall sentiment
    if (positiveCount > negativeCount) {
        printf("Overall Sentiment: 😊 Positive Vibes Only!\n");
    } else if (negativeCount > positiveCount) {
        printf("Overall Sentiment: 😞 Feeling Blue...\n");
    } else {
        printf("Overall Sentiment: 😐 Neutral Mood.\n");
    }
}

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char) str[i]);
    }
}