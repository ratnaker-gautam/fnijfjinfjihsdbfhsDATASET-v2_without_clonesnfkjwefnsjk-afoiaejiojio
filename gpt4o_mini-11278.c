//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MESSAGE_LENGTH 256
#define SPAM_KEYWORDS 5

const char *spamWords[SPAM_KEYWORDS] = {
    "free",
    "money",
    "win",
    "limited time",
    "act now"
};

typedef struct {
    char message[MESSAGE_LENGTH];
    bool isSpam;
} Message;

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

bool containsSpamKeyword(const char *message) {
    for (int i = 0; i < SPAM_KEYWORDS; i++) {
        if (strstr(message, spamWords[i]) != NULL) {
            return true;
        }
    }
    return false;
}

void analyzeMessage(Message *msg) {
    char loweredMessage[MESSAGE_LENGTH];
    strncpy(loweredMessage, msg->message, MESSAGE_LENGTH);
    toLowerCase(loweredMessage);

    if (containsSpamKeyword(loweredMessage)) {
        msg->isSpam = true;
        printf("The message is classified as SPAM.\n");
    } else {
        msg->isSpam = false;
        printf("The message is classified as NOT SPAM.\n");
    }
}

void sanitizeInput(char *input) {
    int i, j = 0;
    for (i = 0; input[i]; i++) {
        if (isprint(input[i])) {
            input[j++] = input[i];
        }
    }
    input[j] = '\0';
}

int main() {
    Message msg;
    
    printf("Enter a message (max %d characters): ", MESSAGE_LENGTH - 1);
    if (fgets(msg.message, sizeof(msg.message), stdin) != NULL) {
        sanitizeInput(msg.message);
        analyzeMessage(&msg);
        
        printf("Your original message was: \"%s\"\n", msg.message);
        
        // Print result
        if (msg.isSpam) {
            printf("WARNING: Detected spam content!\n");
        } else {
            printf("Everything looks good with your message.\n");
        }
    } else {
        fprintf(stderr, "Error reading input.\n");
    }
    
    return 0;
}