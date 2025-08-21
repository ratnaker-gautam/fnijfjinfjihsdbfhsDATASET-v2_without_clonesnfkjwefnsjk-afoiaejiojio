//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_MESSAGE_LENGTH 512
#define MAX_SPAM_WORDS 100
#define MAX_WORD_LENGTH 30

typedef struct {
    char spamWords[MAX_SPAM_WORDS][MAX_WORD_LENGTH];
    int count;
} SpamWordsList;

// Function to initialize the list of spam words
void initSpamWords(SpamWordsList *list) {
    strcpy(list->spamWords[0], "free");
    strcpy(list->spamWords[1], "winner");
    strcpy(list->spamWords[2], "money");
    strcpy(list->spamWords[3], "guarantee");
    strcpy(list->spamWords[4], "discount");
    strcpy(list->spamWords[5], "click here");
    strcpy(list->spamWords[6], "limited time");
    strcpy(list->spamWords[7], "act now");
    strcpy(list->spamWords[8], "urgent");
    strcpy(list->spamWords[9], "special promotion");
    list->count = 10;
}

// Function to check if a message contains spam words
bool containsSpamWords(const char *message, SpamWordsList *list) {
    for (int i = 0; i < list->count; i++) {
        if (strstr(message, list->spamWords[i]) != NULL) {
            return true;
        }
    }
    return false;
}

// Function to preprocess message - converting to lowercase
void preprocessMessage(char *message) {
    for (int i = 0; message[i]; i++) {
        message[i] = tolower(message[i]);
    }
}

// Function to get user input message
void getMessage(char *message) {
    printf("Enter your message (max %d characters):\n", MAX_MESSAGE_LENGTH);
    fgets(message, MAX_MESSAGE_LENGTH, stdin);
    message[strcspn(message, "\n")] = 0;  // Remove trailing newline
}

// Main function
int main() {
    SpamWordsList spamList;
    initSpamWords(&spamList);

    char message[MAX_MESSAGE_LENGTH];
    
    getMessage(message);
    
    preprocessMessage(message);
    
    printf("\nAnalyzing message...\n");

    if (containsSpamWords(message, &spamList)) {
        printf("Alert: Your message contains spam words!\n");
    } else {
        printf("Your message is clean.\n");
    }
    
    // Optional: Notify the user of the spam words found
    printf("\nSpam words found in your message:\n");
    for (int i = 0; i < spamList.count; i++) {
        if (strstr(message, spamList.spamWords[i]) != NULL) {
            printf(" - %s\n", spamList.spamWords[i]);
        }
    }

    return 0;
}