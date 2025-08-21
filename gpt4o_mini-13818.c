//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_LENGTH 1024
#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

// Define positive and negative words
const char *positiveWords[] = {
    "happy", "joy", "love", "excellent", "good", "wonderful", "fantastic", "great", "awesome", "best"
};

const char *negativeWords[] = {
    "sad", "hate", "terrible", "bad", "awful", "worst", "horrible", "angry", "disappointing", "poor"
};

// Function prototypes
void toLowerCase(char *str);
void tokenize(char *text, char words[MAX_WORDS][MAX_WORD_LENGTH], int *wordCount);
int analyzeSentiment(char words[MAX_WORDS][MAX_WORD_LENGTH], int wordCount);

int main() {
    char inputText[MAX_TEXT_LENGTH];
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    int wordCount = 0;
    int sentimentScore;

    printf("Enter your text for sentiment analysis (max %d characters):\n", MAX_TEXT_LENGTH);
    fgets(inputText, MAX_TEXT_LENGTH, stdin);
    // Remove newline character at end of input
    inputText[strcspn(inputText, "\n")] = '\0';

    // Tokenize the input text into words
    tokenize(inputText, words, &wordCount);

    // Analyze sentiment based on words
    sentimentScore = analyzeSentiment(words, wordCount);
    
    // Output the sentiment score
    if (sentimentScore > 0) {
        printf("Positive Sentiment Score: %d\n", sentimentScore);
    } else if (sentimentScore < 0) {
        printf("Negative Sentiment Score: %d\n", sentimentScore);
    } else {
        printf("Neutral Sentiment Score: %d\n", sentimentScore);
    }

    return 0;
}

// Converts a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Tokenizes the input string into words
void tokenize(char *text, char words[MAX_WORDS][MAX_WORD_LENGTH], int *wordCount) {
    char *token;
    const char delimiters[] = " ,.!?;:\n";
    
    token = strtok(text, delimiters);
    while (token != NULL && *wordCount < MAX_WORDS) {
        toLowerCase(token);  // Convert to lowercase
        strcpy(words[*wordCount], token);
        (*wordCount)++;
        token = strtok(NULL, delimiters);
    }
}

// Analyzes the sentiment of tokens
int analyzeSentiment(char words[MAX_WORDS][MAX_WORD_LENGTH], int wordCount) {
    int score = 0;
    int i, j;

    // Count positive words
    for (i = 0; i < wordCount; i++) {
        for (j = 0; j < sizeof(positiveWords) / sizeof(positiveWords[0]); j++) {
            if (strcmp(words[i], positiveWords[j]) == 0) {
                score++;
                break;
            }
        }
    }

    // Count negative words
    for (i = 0; i < wordCount; i++) {
        for (j = 0; j < sizeof(negativeWords) / sizeof(negativeWords[0]); j++) {
            if (strcmp(words[i], negativeWords[j]) == 0) {
                score--;
                break;
            }
        }
    }

    return score;
}