//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MESSAGE_LENGTH 1024
#define MAX_KEYWORDS 10

// Function prototypes
void loadKeywords(char keywords[][20], int *count);
int isSpam(char *message, char keywords[][20], int keywordCount);
void toLowerCase(char *str);

int main() {
    char keywords[MAX_KEYWORDS][20];
    int keywordCount = 0;
    char message[MAX_MESSAGE_LENGTH];
    
    // Load spam keywords from a file
    loadKeywords(keywords, &keywordCount);

    // User prompt
    printf("Enter the message to analyze (max %d characters):\n", MAX_MESSAGE_LENGTH-1);
    fgets(message, MAX_MESSAGE_LENGTH, stdin);
    
    // Remove newline character if present
    size_t len = strlen(message);
    if (len > 0 && message[len - 1] == '\n') {
        message[len - 1] = '\0';
    }

    // Check if the message is spam
    if (isSpam(message, keywords, keywordCount)) {
        printf("Warning: The message is likely spam.\n");
    } else {
        printf("The message is not spam.\n");
    }

    return 0;
}

void loadKeywords(char keywords[][20], int *count) {
    // Sample keywords for spam detection
    const char *sampleKeywords[] = {
        "win", "free", "winner", "money", "cash", "prize", "click here", "act now", "limited time", "offer"
    };
    
    *count = sizeof(sampleKeywords) / sizeof(sampleKeywords[0]);
    
    for (int i = 0; i < *count; i++) {
        strncpy(keywords[i], sampleKeywords[i], 20);
    }
}

int isSpam(char *message, char keywords[][20], int keywordCount) {
    char tempMessage[MAX_MESSAGE_LENGTH];
    strncpy(tempMessage, message, MAX_MESSAGE_LENGTH);

    // Convert message to lowercase for comparison
    toLowerCase(tempMessage);
    
    for (int i = 0; i < keywordCount; i++) {
        if (strstr(tempMessage, keywords[i]) != NULL) {
            printf("Detected keyword: %s\n", keywords[i]);
            return 1; // Message is considered spam
        }
    }
    return 0; // Message is not spam
}

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}