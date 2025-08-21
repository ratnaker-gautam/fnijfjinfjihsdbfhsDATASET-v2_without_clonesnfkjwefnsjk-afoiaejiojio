//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 1024

// Define the spam keywords
char *spam_keywords[] = {
    "free", "money", "lottery", "urgent", "win", "prize",
    "offer", "discount", "sale", "click here", "limited time"
};

// Define the spam phrases
char *spam_phrases[] = {
    "you have won", "you have been selected", "you are a winner",
    "you are entitled to", "you are qualified for", "you have been approved for",
    "click here to claim your prize", "call now to get your free gift",
    "don't miss out on this limited time offer"
};

// Check if the message contains any spam keywords
int check_keywords(char *message) {
    int i;
    for (i = 0; i < sizeof(spam_keywords) / sizeof(char *); i++) {
        if (strstr(message, spam_keywords[i]) != NULL) {
            return 1;
        }
    }
    return 0;
}

// Check if the message contains any spam phrases
int check_phrases(char *message) {
    int i;
    for (i = 0; i < sizeof(spam_phrases) / sizeof(char *); i++) {
        if (strstr(message, spam_phrases[i]) != NULL) {
            return 1;
        }
    }
    return 0;
}

// Check if the message is spam
int is_spam(char *message) {
    if (check_keywords(message) || check_phrases(message)) {
        return 1;
    }
    return 0;
}

// Main function
int main() {
    char message[MAX_LEN];

    printf("Enter the message: ");
    fgets(message, MAX_LEN, stdin);

    // Remove all non-alphabetic characters from the message
    int i;
    for (i = 0; i < strlen(message); i++) {
        if (!isalpha(message[i])) {
            message[i] = ' ';
        }
    }

    // Convert the message to lowercase
    for (i = 0; i < strlen(message); i++) {
        message[i] = tolower(message[i]);
    }

    // Check if the message is spam
    if (is_spam(message)) {
        printf("The message is spam.\n");
    } else {
        printf("The message is not spam.\n");
    }

    return 0;
}