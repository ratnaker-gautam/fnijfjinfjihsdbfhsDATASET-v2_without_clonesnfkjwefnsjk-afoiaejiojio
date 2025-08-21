//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: Ada Lovelace
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Max size for input text and words
#define MAX_TEXT_SIZE 1024
#define MAX_WORD_SIZE 100
#define MAX_WORDS 200

// Function Prototypes
void toLowerCase(char *str);
void tokenizeText(char *text, char words[MAX_WORDS][MAX_WORD_SIZE], int *wordCount);
int analyzeSentiment(char words[MAX_WORDS][MAX_WORD_SIZE], int wordCount);

// Main Function
int main() {
    char text[MAX_TEXT_SIZE];
    char words[MAX_WORDS][MAX_WORD_SIZE];
    int wordCount = 0;
    int sentimentScore = 0;

    printf("Welcome to the Sentiment Analysis Tool!\n");
    printf("Please enter the text you would like to analyze:\n");

    // Input text
    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = 0; // Remove newline character

    // Convert to lowercase
    toLowerCase(text);

    // Tokenize the text
    tokenizeText(text, words, &wordCount);

    // Analyze Sentiment
    sentimentScore = analyzeSentiment(words, wordCount);

    // Display the result
    if (sentimentScore > 0) {
        printf("The sentiment of the text is: Positive (%d)\n", sentimentScore);
    } else if (sentimentScore < 0) {
        printf("The sentiment of the text is: Negative (%d)\n", sentimentScore);
    } else {
        printf("The sentiment of the text is: Neutral (0)\n");
    }

    return 0;
}

// Function to convert string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to tokenize text into words
void tokenizeText(char *text, char words[MAX_WORDS][MAX_WORD_SIZE], int *wordCount) {
    char *token = strtok(text, " ");
    while (token != NULL && *wordCount < MAX_WORDS) {
        strncpy(words[*wordCount], token, MAX_WORD_SIZE - 1);
        words[*wordCount][MAX_WORD_SIZE - 1] = '\0'; // Ensure null termination
        (*wordCount)++;
        token = strtok(NULL, " ");
    }
}

// Function to perform sentiment analysis on the words
int analyzeSentiment(char words[MAX_WORDS][MAX_WORD_SIZE], int wordCount) {
    // Example sentiment dictionary
    const char *positiveWords[] = {
        "happy", "joy", "love", "excellent", "great", "wonderful", "amazing", "fantastic"
    };
    
    const char *negativeWords[] = {
        "sad", "hate", "terrible", "awful", "bad", "horrible", "disappointing", "worst"
    };

    int score = 0;

    // Analyzing the words
    for (int i = 0; i < wordCount; i++) {
        for (int j = 0; j < sizeof(positiveWords) / sizeof(positiveWords[0]); j++) {
            if (strcmp(words[i], positiveWords[j]) == 0) {
                score++;
            }
        }
        for (int j = 0; j < sizeof(negativeWords) / sizeof(negativeWords[0]); j++) {
            if (strcmp(words[i], negativeWords[j]) == 0) {
                score--;
            }
        }
    }

    return score;
}