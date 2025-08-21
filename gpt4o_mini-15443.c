//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_KEYWORDS 10
#define BUFFER_SIZE 256

// Function prototypes
void initSpamKeywords(char keywords[MAX_KEYWORDS][BUFFER_SIZE]);
int detectSpam(char *message, char keywords[MAX_KEYWORDS][BUFFER_SIZE]);
void toLowerCase(char *str);
bool checkKeyword(char *message, char *keyword);

int main() {
    char spamKeywords[MAX_KEYWORDS][BUFFER_SIZE];
    char inputMessage[BUFFER_SIZE];
    
    initSpamKeywords(spamKeywords);

    printf("Enter your message (type 'exit' to quit):\n");
    
    while (1) {
        printf("> ");
        fgets(inputMessage, BUFFER_SIZE, stdin);
        
        // Remove the newline character from the input
        inputMessage[strcspn(inputMessage, "\n")] = 0;

        // Exit condition
        if (strcmp(inputMessage, "exit") == 0) {
            break;
        }

        // Detect spam in the input message
        int spamCount = detectSpam(inputMessage, spamKeywords);
        if (spamCount > 0) {
            printf("Warning: Your message is likely spam! Detected %d spam keyword(s).\n", spamCount);
        } else {
            printf("Your message seems fine.\n");
        }
    }

    printf("Goodbye!\n");
    return 0;
}

// Function to initialize spam keywords
void initSpamKeywords(char keywords[MAX_KEYWORDS][BUFFER_SIZE]) {
    strcpy(keywords[0], "free");
    strcpy(keywords[1], "win");
    strcpy(keywords[2], "winner");
    strcpy(keywords[3], "guarantee");
    strcpy(keywords[4], "cash");
    strcpy(keywords[5], "prize");
    strcpy(keywords[6], "click here");
    strcpy(keywords[7], "limited time");
    strcpy(keywords[8], "urgent");
    strcpy(keywords[9], "risk-free");
}

// Function to detect spam in the message
int detectSpam(char *message, char keywords[MAX_KEYWORDS][BUFFER_SIZE]) {
    int spamCount = 0;
    char messageCopy[BUFFER_SIZE];
    
    // Create a lowercase copy of the message for case-insensitive comparison
    strcpy(messageCopy, message);
    toLowerCase(messageCopy);

    for (int i = 0; i < MAX_KEYWORDS; i++) {
        if (checkKeyword(messageCopy, keywords[i])) {
            spamCount++;
        }
    }
    return spamCount;
}

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to check for the presence of a keyword in the message
bool checkKeyword(char *message, char *keyword) {
    return strstr(message, keyword) != NULL;
}