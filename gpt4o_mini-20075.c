//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256

// Structure to hold message data
typedef struct {
    char message[MAX_LENGTH];
    int spamScore;
} Message;

// Function to check if a message is spam
int isSpam(const char *message) {
    int score = 0;
    
    // Simple keyword-based spam detection
    const char *spamKeywords[] = {
        "win", "free", "winner", 
        "cash", "prize", "urgent", 
        "act now", "exclusive", "offer", 
        "risk-free", "Click here", "limited time" 
    };
    
    // Increase score based on the number of spam keywords found
    for (int i = 0; i < sizeof(spamKeywords) / sizeof(spamKeywords[0]); i++) {
        if (strstr(message, spamKeywords[i]) != NULL) {
            score += 10; // Increase score by 10 for each keyword found
        }
    }

    // Check for long messages
    if (strlen(message) > 200) {
        score += 20; // Long messages might be spam
    }

    // Check for excessive capitalization
    int uppercaseCount = 0;
    for (const char *ptr = message; *ptr != '\0'; ptr++) {
        if (isupper((unsigned char)*ptr)) {
            uppercaseCount++;
        }
    }
    if (uppercaseCount > strlen(message) / 2) {
        score += 30; // Excessive uppercase letters indicate spam
    }

    return score;
}

// Function to print the results
void printResults(Message messages[], int count) {
    printf("\n--- Spam Detection Results ---\n");
    for (int i = 0; i < count; i++) {
        printf("Message: %s\n", messages[i].message);
        printf("Spam Score: %d\n", messages[i].spamScore);
        if (messages[i].spamScore > 50) {
            printf("Result: SPAM\n");
        } else {
            printf("Result: NOT SPAM\n");
        }
        printf("-----------------------------------\n");
    }
}

int main() {
    Message messages[MAX_MESSAGES];
    int count = 0;

    printf("Welcome to the Spam Detection System!\n");
    printf("Please enter messages (type 'exit' to finish):\n");

    while (count < MAX_MESSAGES) {
        printf("Enter message %d: ", count + 1);
        fgets(messages[count].message, MAX_LENGTH, stdin);
        
        // Remove the newline character from input
        size_t len = strlen(messages[count].message);
        if (len > 0 && messages[count].message[len - 1] == '\n') {
            messages[count].message[len - 1] = '\0';
        }

        // Exit condition
        if (strcmp(messages[count].message, "exit") == 0) {
            break;
        }

        // Calculate spam score
        messages[count].spamScore = isSpam(messages[count].message);
        count++;
    }

    // Print the results
    printResults(messages, count);

    return 0;
}