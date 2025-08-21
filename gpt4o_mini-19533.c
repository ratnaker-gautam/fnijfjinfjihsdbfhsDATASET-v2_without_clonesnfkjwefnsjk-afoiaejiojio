//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: funny
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256

// A spam dictionary filled with suspicious words
const char* spamWords[] = {
    "money", "win", "free", "offer", "call now", "click here", 
    "subscribe", "Congratulations", "exclusive", "guarantee"
};
const int spamWordCount = sizeof(spamWords) / sizeof(spamWords[0]);

// Function prototypes
void detectSpam(char messages[MAX_MESSAGES][MAX_LENGTH], int count);
int isSpam(char *message);
void createFunnyResponse(char *response, int isSpam);

// Main function
int main() {
    char messages[MAX_MESSAGES][MAX_LENGTH];
    int count = 0;
    int maxMessages = MAX_MESSAGES;

    // Adding some messages for detection as if they were received
    printf("Welcome to the Spam Detection System!\n");
    printf("Enter your messages one by one. Type 'STOP' to finish:\n");

    while (count < maxMessages) {
        fgets(messages[count], MAX_LENGTH, stdin);
        if (strncmp(messages[count], "STOP", 4) == 0) {
            break;
        }
        count++;
    }

    detectSpam(messages, count);
    printf("Goodbye! Stay spam-free!\n");
    
    return 0;
}

// Function to detect spam messages
void detectSpam(char messages[MAX_MESSAGES][MAX_LENGTH], int count) {
    printf("\nAnalyzing messages...\n\n");

    for (int i = 0; i < count; i++) {
        if (isSpam(messages[i])) {
            char response[MAX_LENGTH];
            createFunnyResponse(response, 1); // it's spam!
            printf("Message %d: \" %s \" - %s\n", i + 1, messages[i], response);
        } else {
            char response[MAX_LENGTH];
            createFunnyResponse(response, 0); // it's clean!
            printf("Message %d: \" %s \" - %s\n", i + 1, messages[i], response);
        }
    }
}

// Function to determine if a message is spam
int isSpam(char *message) {
    for (int i = 0; i < spamWordCount; i++) {
        if (strstr(message, spamWords[i]) != NULL) {
            return 1; // It's spam, oh no!
        }
    }
    return 0; // No spam detected!
}

// Function to generate a funny response based on spam detection
void createFunnyResponse(char *response, int isSpam) {
    if (isSpam) {
        const char* responses[] = {
            "That's a spicy spam!",
            "Looks like someone is trying to sell me a bridge!",
            "Spam alert! Get the jelly!",
            "I smell fishy offers!",
            "STOP! Spam police incoming!"
        };
        sprintf(response, "%s", responses[rand() % (sizeof(responses) / sizeof(responses[0]))]);
    } else {
        const char* responses[] = {
            "All clear! No spam pancakes here.",
            "This message is as clean as a whistle!",
            "Hooray! No spam for you!",
            "You are free to proceed, spam-less!",
            "Normal message detected! Keep on typing!"
        };
        sprintf(response, "%s", responses[rand() % (sizeof(responses) / sizeof(responses[0]))]);
    }
}