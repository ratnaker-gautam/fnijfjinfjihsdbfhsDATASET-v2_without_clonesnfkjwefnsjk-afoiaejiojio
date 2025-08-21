//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: cheerful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256
#define POSITIVE_WORDS 5
#define NEGATIVE_WORDS 5

// Arrays to hold some cheerful keywords
const char *positiveWords[POSITIVE_WORDS] = {"happy", "joy", "love", "wonderful", "amazing"};
const char *negativeWords[NEGATIVE_WORDS] = {"sad", "hate", "awful", "terrible", "bad"};

// Function to convert input to lowercase
void toLowerCase(char *input) {
    for (int i = 0; input[i]; i++) {
        input[i] = tolower(input[i]);
    }
}

// Function to analyze sentiment
void analyzeSentiment(const char *input) {
    int positiveCount = 0;
    int negativeCount = 0;

    // Tokenize the input
    char *token;
    char inputCopy[MAX_INPUT_LENGTH];
    strncpy(inputCopy, input, MAX_INPUT_LENGTH);
    token = strtok(inputCopy, " ");

    while (token != NULL) {
        for (int i = 0; i < POSITIVE_WORDS; i++) {
            if (strcmp(token, positiveWords[i]) == 0) {
                positiveCount++;
            }
        }
        for (int j = 0; j < NEGATIVE_WORDS; j++) {
            if (strcmp(token, negativeWords[j]) == 0) {
                negativeCount++;
            }
        }
        token = strtok(NULL, " ");
    }
    
    // Print the analysis result
    printf("Positive words found: %d\n", positiveCount);
    printf("Negative words found: %d\n", negativeCount);
    
    if (positiveCount > negativeCount) {
        printf("\nThe sentiment is: 😊 Positive! Keep shining bright!\n");
    } else if (negativeCount > positiveCount) {
        printf("\nThe sentiment is: 😞 Negative! But remember, after rain comes sunshine!\n");
    } else {
        printf("\nThe sentiment is: 😐 Neutral! A perfect time to spread kindness!\n");
    }
}

int main() {
    char userInput[MAX_INPUT_LENGTH];

    printf("Welcome to the Cheerful Sentiment Analysis Tool! 🎉\n");
    printf("Please enter your cheerful thoughts (max length %d):\n", MAX_INPUT_LENGTH);
    
    // Get input from the user
    if (fgets(userInput, sizeof(userInput), stdin) != NULL) {
        toLowerCase(userInput);
        analyzeSentiment(userInput);
    } else {
        printf("Oops! It seems we had a little hiccup reading your input. Please try again! ☺️\n");
    }
    
    printf("\nThank you for using our tool! Remember to spread joy everywhere! ✨\n");
    return 0;
}