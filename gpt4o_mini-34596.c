//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINES 1000
#define MAX_LINE_LENGTH 256

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    for(int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to calculate the sentiment score of a line
int calculateSentimentScore(const char *line) {
    const char *positiveWords[] = {"happy", "joy", "love", "great", "fantastic", "good", "smile"};
    const char *negativeWords[] = {"sad", "bad", "angry", "hate", "terrible", "awful", "cry"};
    int score = 0;

    char *lineCopy = strdup(line);
    toLowerCase(lineCopy);
    
    char *word = strtok(lineCopy, " ");
    while(word != NULL) {
        for(int i = 0; i < sizeof(positiveWords)/sizeof(positiveWords[0]); i++) {
            if(strcmp(word, positiveWords[i]) == 0) {
                score++;
                break;
            }
        }
        for(int j = 0; j < sizeof(negativeWords)/sizeof(negativeWords[0]); j++) {
            if(strcmp(word, negativeWords[j]) == 0) {
                score--;
                break;
            }
        }
        word = strtok(NULL, " ");
    }
    
    free(lineCopy);
    return score;
}

// Function to analyze the sentiment of the entire text
void analyzeSentiment(const char *lines[], int lineCount) {
    int totalScore = 0;

    for(int i = 0; i < lineCount; i++) {
        int lineScore = calculateSentimentScore(lines[i]);
        totalScore += lineScore;

        printf("Line %d: \"%s\" has a sentiment score of %d.\n", i + 1, lines[i], lineScore);
    }

    printf("Total sentiment score: %d\n", totalScore);

    if(totalScore > 0) {
        printf("Overall sentiment: Positive!\n");
    } else if(totalScore < 0) {
        printf("Overall sentiment: Negative!\n");
    } else {
        printf("Overall sentiment: Neutral.\n");
    }
}

int main() {
    char *lines[MAX_LINES];
    int lineCount = 0;
    char buffer[MAX_LINE_LENGTH];

    printf("Welcome to the Creative Sentiment Analysis Tool!\n");
    printf("Please enter the lines of text to analyze (type 'exit' to finish):\n");

    while(lineCount < MAX_LINES) {
        printf("Line %d: ", lineCount + 1);
        fgets(buffer, sizeof(buffer), stdin);

        // Remove newline character
        buffer[strcspn(buffer, "\n")] = 0;

        // Exit condition
        if(strcmp(buffer, "exit") == 0) {
            break;
        }

        lines[lineCount] = strdup(buffer);
        lineCount++;
    }

    if(lineCount > 0) {
        analyzeSentiment((const char **)lines, lineCount);
    } else {
        printf("No lines were entered for analysis.\n");
    }

    // Free allocated memory
    for(int i = 0; i < lineCount; i++) {
        free(lines[i]);
    }

    return 0;
}