//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_INPUT_LENGTH 1024
#define MAX_KEYWORDS 10

typedef struct {
    char keywords[MAX_KEYWORDS][50];
    int count;
} KeywordList;

// Function to initialize the KeywordList with some predefined spam keywords
void initializeKeywords(KeywordList *kl) {
    strcpy(kl->keywords[0], "free");
    strcpy(kl->keywords[1], "money");
    strcpy(kl->keywords[2], "win");
    strcpy(kl->keywords[3], "prize");
    strcpy(kl->keywords[4], "cash");
    strcpy(kl->keywords[5], "urgent");
    strcpy(kl->keywords[6], "exclusive");
    strcpy(kl->keywords[7], "limited offer");
    strcpy(kl->keywords[8], "act now");
    strcpy(kl->keywords[9], "buy now");
    kl->count = 10;
}

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to check if a message is spam based on keywords
bool isSpam(const char *message, KeywordList *kl) {
    char lowerMessage[MAX_INPUT_LENGTH];
    strcpy(lowerMessage, message);
    toLowerCase(lowerMessage);

    for (int i = 0; i < kl->count; i++) {
        if (strstr(lowerMessage, kl->keywords[i]) != NULL) {
            return true; // Keyword found, it is spam
        }
    }
    return false; // No keywords found, not spam
}

// Function to read user input
void readInput(char *buffer, size_t size) {
    printf("Enter a message (type 'exit' to quit): ");
    fgets(buffer, size, stdin);
    buffer[strcspn(buffer, "\n")] = 0; // Remove trailing newline
}

// Main function
int main() {
    KeywordList keywordList;
    initializeKeywords(&keywordList);
    
    char userInput[MAX_INPUT_LENGTH];

    while (true) {
        readInput(userInput, sizeof(userInput));

        if (strcmp(userInput, "exit") == 0) {
            break; // Exit the loop
        }

        if (isSpam(userInput, &keywordList)) {
            printf("This message is identified as spam!\n");
        } else {
            printf("This message seems to be legitimate.\n");
        }
    }

    printf("Exiting the Spam Detection System.\n");
    return 0;
}