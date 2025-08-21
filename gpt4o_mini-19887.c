//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MESSAGE_LENGTH 256
#define SPAM_KEYWORDS 5
#define THRESHOLD 3

const char *spamKeywords[SPAM_KEYWORDS] = {
    "win", "free", "winner", "money", "click"
};

typedef struct {
    char message[MESSAGE_LENGTH];
    int spamCount;
    bool isSpam;
} Message;

void initializeMessage(Message *msg) {
    msg->spamCount = 0;
    msg->isSpam = false;
    memset(msg->message, 0, sizeof(msg->message));
}

void detectSpam(Message *msg) {
    for (int i = 0; i < SPAM_KEYWORDS; i++) {
        if (strstr(msg->message, spamKeywords[i]) != NULL) {
            msg->spamCount++;
        }
    }

    if (msg->spamCount >= THRESHOLD) {
        msg->isSpam = true;
    }
}

void inputMessage(Message *msg) {
    printf("Enter your message (max %d characters): ", MESSAGE_LENGTH - 1);
    fgets(msg->message, MESSAGE_LENGTH, stdin);

    // Remove newline character if present
    size_t len = strlen(msg->message);
    if (len > 0 && msg->message[len - 1] == '\n') {
        msg->message[len - 1] = '\0';
    }
}

void displayResults(const Message *msg) {
    if (msg->isSpam) {
        printf("Spam detected!\n");
        printf("Keywords detected: %d\n", msg->spamCount);
    } else {
        printf("This message is not spam.\n");
    }
}

int main() {
    Message msg;
    char choice;

    do {
        initializeMessage(&msg);
        inputMessage(&msg);
        detectSpam(&msg);
        displayResults(&msg);

        printf("Do you want to check another message? (y/n): ");
        choice = getchar();
        while (getchar() != '\n');  // Clear the input buffer
    } while (choice == 'y' || choice == 'Y');

    printf("Thank you for using the Spam Detection System!\n");
    return 0;
}