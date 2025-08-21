//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 512
#define MAX_WORD_LENGTH 50
#define MAX_WORDS 1000

// Function prototypes
void analyzeSentiments(char *line);
int isPositiveWord(char *word);
int isNegativeWord(char *word);
void toLowerCase(char *str);

const char *positiveWords[] = {
    "happy", "good", "great", "fantastic", "excellent", "love", "joy", "amazing", NULL
};

const char *negativeWords[] = {
    "sad", "bad", "terrible", "horrible", "awful", "hate", "angry", "disappointed", NULL
};

int main() {
    char line[MAX_LINE_LENGTH];

    printf("Welcome to the sentiment analysis tool!\n");
    printf("Please enter text for analysis (type 'exit' to terminate):\n");

    while (1) {
        printf("> ");
        if (fgets(line, sizeof(line), stdin) == NULL) {
            break; // End on input error
        }

        // Remove newline character from the input line
        line[strcspn(line, "\n")] = 0;

        // Exit if user types 'exit'
        if (strcmp(line, "exit") == 0) {
            break;
        }

        // Analyze the sentiments in the input line
        analyzeSentiments(line);
    }

    printf("Thank you for using the sentiment analysis tool!\n");
    return 0;
}

void analyzeSentiments(char *line) {
    char *words[MAX_WORDS];
    char *token;
    int positiveCount = 0;
    int negativeCount = 0;

    // Tokenize the input line into words
    token = strtok(line, " ");
    int index = 0;
    while (token != NULL && index < MAX_WORDS) {
        words[index++] = token;
        token = strtok(NULL, " ");
    }

    // Analyze each word
    for (int i = 0; i < index; i++) {
        char lowerWord[MAX_WORD_LENGTH];
        strcpy(lowerWord, words[i]);
        toLowerCase(lowerWord);

        if (isPositiveWord(lowerWord)) {
            positiveCount++;
        } else if (isNegativeWord(lowerWord)) {
            negativeCount++;
        }
    }

    // Print analysis results
    printf("Sentiment Analysis Result:\n");
    printf("Positive words count: %d\n", positiveCount);
    printf("Negative words count: %d\n", negativeCount);
    
    if (positiveCount > negativeCount) {
        printf("Overall sentiment: Positive\n");
    } else if (negativeCount > positiveCount) {
        printf("Overall sentiment: Negative\n");
    } else {
        printf("Overall sentiment: Neutral\n");
    }
}

int isPositiveWord(char *word) {
    for (int i = 0; positiveWords[i] != NULL; i++) {
        if (strcmp(word, positiveWords[i]) == 0) {
            return 1; // Positive word found
        }
    }
    return 0; // No positive word found
}

int isNegativeWord(char *word) {
    for (int i = 0; negativeWords[i] != NULL; i++) {
        if (strcmp(word, negativeWords[i]) == 0) {
            return 1; // Negative word found
        }
    }
    return 0; // No negative word found
}

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]); // Convert to lower case
    }
}