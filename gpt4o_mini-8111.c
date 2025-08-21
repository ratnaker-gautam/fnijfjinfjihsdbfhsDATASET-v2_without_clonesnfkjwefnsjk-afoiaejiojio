//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

// Define the maximum message length
#define MAX_MESSAGE_LENGTH 1024
// Define a threshold for spam detection
#define SPAM_THRESHOLD 5

// Function to count the occurrences of a word in a message
int countWordOccurrence(const char *message, const char *word) {
    int count = 0;
    const char *temp = message;
    
    while ((temp = strstr(temp, word)) != NULL) {
        count++;
        temp += strlen(word);
    }
    
    return count;
}

// Function to check if a message is spam
bool isSpam(const char *message) {
    // Words to check for spam
    const char *spamWords[] = {
        "FREE", "WIN", "CASH", "CLICK", "BUY", "NOW", "LIMITED", "ACT NOW", "GUARANTEED", "BLOOD", "PRIZE"
    };
    int totalSpamCount = 0;

    // Convert message to uppercase for case-insensitive comparison
    char upperMessage[MAX_MESSAGE_LENGTH];
    for (int i = 0; message[i]; i++) {
        upperMessage[i] = toupper(message[i]);
    }
    upperMessage[strlen(message)] = '\0'; // Null-terminate the string

    // Count spam words
    for (int i = 0; i < sizeof(spamWords) / sizeof(spamWords[0]); i++) {
        int count = countWordOccurrence(upperMessage, spamWords[i]);
        totalSpamCount += count;
        printf("Detected '%s' %d time(s) in the message.\n", spamWords[i], count);
    }

    // Analyzing the total spam count
    printf("Total spam words detected: %d\n", totalSpamCount);
    return totalSpamCount >= SPAM_THRESHOLD;
}

// Main function to test the spam detection system
int main() {
    char message[MAX_MESSAGE_LENGTH];

    printf("Enter your message (max %d characters):\n", MAX_MESSAGE_LENGTH);
    fgets(message, sizeof(message), stdin);
    
    // Remove newline character from fgets
    size_t len = strlen(message);
    if (len > 0 && message[len - 1] == '\n') {
        message[len - 1] = '\0';
    }

    // Check if the message is spam
    if (isSpam(message)) {
        printf("🚨 SHOCK ALERT! 🚨 This message is classified as SPAM! 🚨\n");
    } else {
        printf("✅ This message seems to be safe. ✅\n");
    }

    return 0;
}