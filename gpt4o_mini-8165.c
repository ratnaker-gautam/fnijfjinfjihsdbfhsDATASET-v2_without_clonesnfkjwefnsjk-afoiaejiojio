//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEYWORDS 100

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to check if a word is in the keyword array
int isKeywordInList(const char *word, const char *keywords[], int keywordCount) {
    for (int i = 0; i < keywordCount; i++) {
        if (strcmp(word, keywords[i]) == 0) {
            return 1; // Found the word in the keyword list
        }
    }
    return 0; // Not found
}

// Function to analyze the sentiment of a line
int analyzeSentiment(char *line, const char *positiveKeywords[], int positiveCount, const char *negativeKeywords[], int negativeCount) {
    int sentimentScore = 0;
    char *token = strtok(line, " \n");
    
    while (token != NULL) {
        toLowerCase(token);
        
        if (isKeywordInList(token, positiveKeywords, positiveCount)) {
            sentimentScore++; // Increment score for positive words
        } else if (isKeywordInList(token, negativeKeywords, negativeCount)) {
            sentimentScore--; // Decrement score for negative words
        }
        
        token = strtok(NULL, " \n"); // Get next token
    }
    
    return sentimentScore; // Return the sentiment score
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: ./sentiment_analysis <filename>\n");
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    // Define positive and negative keywords
    const char *positiveKeywords[MAX_KEYWORDS] = {"good", "great", "happy", "love", "excellent", "fantastic", "amazing", "positive", "joy", "wonderful"};
    const char *negativeKeywords[MAX_KEYWORDS] = {"bad", "terrible", "sad", "hate", "awful", "horrible", "negative", "angry", "worse", "disappointing"};

    int positiveCount = 10;
    int negativeCount = 10;
    char line[MAX_LINE_LENGTH];
    int totalSentimentScore = 0;
    int lineCount = 0;

    // Read each line from the file
    while (fgets(line, sizeof(line), file)) {
        int sentimentScore = analyzeSentiment(line, positiveKeywords, positiveCount, negativeKeywords, negativeCount);
        totalSentimentScore += sentimentScore;
        lineCount++;
        printf("Line %d sentiment score: %d\n", lineCount, sentimentScore);
    }

    fclose(file);

    // Final sentiment analysis
    printf("Total sentiment score: %d\n", totalSentimentScore);
    
    if (totalSentimentScore > 0) {
        printf("Overall sentiment: Positive\n");
    } else if (totalSentimentScore < 0) {
        printf("Overall sentiment: Negative\n");
    } else {
        printf("Overall sentiment: Neutral\n");
    }

    return 0;
}