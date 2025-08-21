//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: Alan Turing
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_LENGTH 1024
#define SPAM_WORDS_COUNT 10
#define BOOLEAN int
#define TRUE 1
#define FALSE 0

// Function prototypes
void convertToLower(char *str);
BOOLEAN checkForSpam(char *text);
void logSpamMessage(char *text);
void analyzeText(char *text);

// Array of common spam words
const char *spamWords[SPAM_WORDS_COUNT] = {
    "win", "free", "winner", "click", "buy now",
    "urgent", "offer", "discount", "money", "cash"
};

// Main program
int main() {
    char inputText[MAX_TEXT_LENGTH];

    printf("Welcome to the Spam Detection System.\n");
    printf("Please enter the text you wish to analyze:\n");

    // Get user input
    fgets(inputText, MAX_TEXT_LENGTH, stdin);
    inputText[strcspn(inputText, "\n")] = 0; // Remove trailing newline

    // Analyze the provided text
    analyzeText(inputText);

    return 0;
}

// Function to convert string to lowercase
void convertToLower(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to check if the text contains spam words
BOOLEAN checkForSpam(char *text) {
    for (int i = 0; i < SPAM_WORDS_COUNT; i++) {
        if (strstr(text, spamWords[i]) != NULL) {
            return TRUE;
        }
    }
    return FALSE;
}

// Function to log spam message
void logSpamMessage(char *text) {
    FILE *file = fopen("spam_log.txt", "a");
    if (file != NULL) {
        fprintf(file, "Spam Detected: %s\n", text);
        fclose(file);
    } else {
        printf("Error logging spam message.\n");
    }
}

// Function to analyze the input text
void analyzeText(char *text) {
    // Convert text to lowercase for comparison
    convertToLower(text);

    // Check if the text contains spam characteristics
    if (checkForSpam(text)) {
        printf("Spam detected in the provided text!\n");
        logSpamMessage(text);
    } else {
        printf("No spam detected. The text is safe.\n");
    }
}