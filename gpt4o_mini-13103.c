//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function prototypes
void analyzeSentiment(const char *sentence);
int getSentimentScore(const char *sentence);
void displaySentimentResult(int score);

int main() {
    char text[1000];
    
    printf("Welcome to the Sherlock Holmes Sentiment Analysis Tool\n");
    printf("Please enter the text you wish to analyze (max 1000 characters). Type 'exit' to quit:\n");
    
    while (1) {
        printf("Input: ");
        fgets(text, sizeof(text), stdin);
        text[strcspn(text, "\n")] = 0; // Remove the trailing newline

        if (strcmp(text, "exit") == 0) {
            break;
        }

        analyzeSentiment(text);
    }

    printf("Thank you for using the tool. Farewell!\n");
    return 0;
}

// Function to analyze the sentiment of the given sentence.
void analyzeSentiment(const char *sentence) {
    int score = getSentimentScore(sentence);
    displaySentimentResult(score);
}

// Function to calculate sentiment score based on sentiment words.
int getSentimentScore(const char *sentence) {
    int score = 0;
    const char *positiveWords[] = {"great", "happy", "joy", "love", "excellent", "fantastic", "wonderful"};
    const char *negativeWords[] = {"bad", "sad", "hate", "terrible", "awful", "horrible", "worst"};
    
    char *token = strtok(sentence, " ");
    while (token != NULL) {
        for (int i = 0; i < sizeof(positiveWords)/sizeof(positiveWords[0]); i++) {
            if (strcasecmp(token, positiveWords[i]) == 0) {
                score++;
                break;
            }
        }
        for (int j = 0; j < sizeof(negativeWords)/sizeof(negativeWords[0]); j++) {
            if (strcasecmp(token, negativeWords[j]) == 0) {
                score--;
                break;
            }
        }
        token = strtok(NULL, " ");
    }
    
    return score;
}

// Function to display the result of the sentiment analysis.
void displaySentimentResult(int score) {
    if (score > 0) {
        printf("The sentiment is Positive (Score: %d)\n", score);
    } else if (score < 0) {
        printf("The sentiment is Negative (Score: %d)\n", score);
    } else {
        printf("The sentiment is Neutral (Score: %d)\n", score);
    }
}