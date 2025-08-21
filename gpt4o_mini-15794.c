//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: happy
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_TEXT_LENGTH 1000
#define SPAM_KEYWORDS_COUNT 5

// Function Declarations
void displayWelcomeMessage();
void getInput(char *inputText);
bool isSpam(const char *text);
void displayResult(bool spam);

// List of spam keywords
const char *spamKeywords[SPAM_KEYWORDS_COUNT] = {
    "win", "free", "click", "urgent", "money"
};

int main() {
    displayWelcomeMessage();
    
    char inputText[MAX_TEXT_LENGTH];
    getInput(inputText);

    if (isSpam(inputText)) {
        displayResult(true);
    } else {
        displayResult(false);
    }

    return 0;
}

void displayWelcomeMessage() {
    printf("======================================\n");
    printf("  Welcome to the Happy Spam Detector! \n");
    printf("======================================\n");
    printf("Please enter the text to analyze (max %d characters):\n", MAX_TEXT_LENGTH - 1);
}

void getInput(char *inputText) {
    fgets(inputText, MAX_TEXT_LENGTH, stdin);
    inputText[strcspn(inputText, "\n")] = '\0';  // Remove newline character
}

bool isSpam(const char *text) {
    for (int i = 0; i < SPAM_KEYWORDS_COUNT; i++) {
        if (strstr(text, spamKeywords[i]) != NULL) {
            return true;  // Found a spam keyword
        }
    }
    return false;  // No spam keywords found
}

void displayResult(bool spam) {
    if (spam) {
        printf("🎉 Hooray! This message contains spam! 🎉\n");
        printf("It's looking for some unsuspecting recipients.\n");
    } else {
        printf("😊 All clear! This message is safe and sound! 😊\n");
        printf("No spammy keywords detected.\n");
    }
}