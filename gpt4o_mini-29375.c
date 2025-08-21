//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: retro
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256

// Structure to hold individual messages
typedef struct {
    char content[MAX_LENGTH];
} Message;

// Function prototypes
void collectMessages(Message messages[], int *count);
int detectSpam(const Message messages[], int count);
void printSpamReport(const Message messages[], int spamCount);

int main() {
    Message messages[MAX_MESSAGES];
    int messageCount = 0;
    
    printf("Welcome to the Retro Spam Detection System!\n");
    printf("Please enter messages (Type 'DONE' to finish):\n");
    
    // Collect messages from user
    collectMessages(messages, &messageCount);
    
    // Detect any spam messages
    int spamCount = detectSpam(messages, messageCount);
    
    // Print the spam report
    printSpamReport(messages, spamCount);

    return 0;
}

// Function to collect messages
void collectMessages(Message messages[], int *count) {
    while (*count < MAX_MESSAGES) {
        printf("Message %d: ", *count + 1);
        fgets(messages[*count].content, MAX_LENGTH, stdin);
        
        // Remove trailing newline character
        messages[*count].content[strcspn(messages[*count].content, "\n")] = 0;

        // Check if user wants to finish
        if (strcmp(messages[*count].content, "DONE") == 0) {
            break;
        }

        (*count)++;
    }
}

// Function to detect spam messages based on simple keywords
int detectSpam(const Message messages[], int count) {
    char *spamKeywords[] = {"win", "free", "click here", "congratulations", "call now"};
    int spamCount = 0;

    printf("\nDetecting spam messages...\n");
    
    for (int i = 0; i < count; i++) {
        for (int j = 0; j < sizeof(spamKeywords) / sizeof(spamKeywords[0]); j++) {
            if (strstr(messages[i].content, spamKeywords[j]) != NULL) {
                spamCount++;
                printf("Spam detected: \" %s \"\n", messages[i].content);
                break; // Stop checking other keywords for this message
            }
        }
    }
    
    return spamCount;
}

// Function to print the spam report
void printSpamReport(const Message messages[], int spamCount) {
    printf("\nSpam Detection Report:\n");
    printf("Total messages analyzed: %d\n", spamCount);
    
    if (spamCount > 0) {
        printf("You have %d spam messages:\n", spamCount);
        for (int i = 0; i < spamCount; i++) {
            printf(" - Spam Message %d: \"%s\"\n", i + 1, messages[i].content);
        }
    } else {
        printf("All messages are clean. No spam detected.\n");
    }
}