//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: active
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_TEXT_LENGTH 1024
#define MAX_KEYWORDS 10

// Function prototype declarations
void getInputText(char *text, int maxLength);
void detectSpam(char *text, const char *keywords[], int keywordCount);
void toLowerCase(char *str);

// Main function
int main() {
    char inputText[MAX_TEXT_LENGTH];
    const char *spamKeywords[MAX_KEYWORDS] = {
        "free",
        "click here",
        "winner",
        "buy now",
        "limited time offer",
        "subscribe",
        "call now",
        "money back",
        "instant",
        "act now"
    };

    int keywordCount = sizeof(spamKeywords) / sizeof(spamKeywords[0]);

    printf("Welcome to the Spam Detection System!\n");
    printf("Please enter the text to be analyzed (max %d characters):\n", MAX_TEXT_LENGTH - 1);
    
    getInputText(inputText, MAX_TEXT_LENGTH);
    printf("\nAnalyzing your text...\n");
    
    detectSpam(inputText, spamKeywords, keywordCount);
    
    return 0;
}

// Function to get input text from the user
void getInputText(char *text, int maxLength) {
    if (fgets(text, maxLength, stdin) != NULL) {
        text[strcspn(text, "\n")] = 0;  // Remove the newline character
    }
}

// Function to detect spam in the input text
void detectSpam(char *text, const char *keywords[], int keywordCount) {
    int found = 0;

    toLowerCase(text);  // Convert text to lowercase to improve matching

    for (int i = 0; i < keywordCount; i++) {
        if (strstr(text, keywords[i]) != NULL) {
            printf("Spam detected: \"%s\"\n", keywords[i]);
            found = 1;
        }
    }
    
    if (!found) {
        printf("No spam detected in the text.\n");
    }
}

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}