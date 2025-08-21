//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: medieval
#include <stdio.h>
#include <string.h>

// Define the number of knights who may send messages
#define MAX_KNIGHTS 100
// Define the maximum length of messages
#define MAX_MESSAGE_LENGTH 512

// Declare a structure to represent a knight
typedef struct {
    char name[50];
    char messages[MAX_KNIGHTS][MAX_MESSAGE_LENGTH];
    int message_count;
} Knight;

// Function to send a message from one knight to another
void send_message(Knight *sender, Knight *receiver, const char *message) {
    if (sender->message_count < MAX_KNIGHTS) {
        strncpy(sender->messages[sender->message_count], message, MAX_MESSAGE_LENGTH);
        sender->message_count++;
        printf("%s hath sent a message to %s: \"%s\"\n", sender->name, receiver->name, message);
    } else {
        printf("%s hath no more space to send messages!\n", sender->name);
    }
}

// Function to define what constitutes spam
int is_spam(const char *message) {
    const char *spam_keywords[] = {"gold", "treasure", "urgent", "free", "now", "win"};
    int spam_count = 0;

    // Check message against known spam keywords
    for (int i = 0; i < sizeof(spam_keywords) / sizeof(spam_keywords[0]); i++) {
        if (strstr(message, spam_keywords[i]) != NULL) {
            spam_count++;
        }
    }

    // Consider it spam if too many spam keywords are present
    return spam_count >= 2;
}

// Function to filter messages for spam
void filter_messages(Knight *receiver) {
    printf("Filtering messages for %s...\n", receiver->name);
    for (int i = 0; i < receiver->message_count; i++) {
        if (is_spam(receiver->messages[i])) {
            printf("WARNING! Spam detected: \"%s\"\n", receiver->messages[i]);
        } else {
            printf("Message received: \"%s\"\n", receiver->messages[i]);
        }
    }
}

// The kingdom's main function
int main() {
    Knight knights[MAX_KNIGHTS] = {
        {"Sir Lancelot", {}, 0},
        {"Lady Guinevere", {}, 0},
        {"Sir Gawain", {}, 0}
    };

    // The knights send messages to one another
    send_message(&knights[0], &knights[1], "Greetings, my lady! You must act now to win the contest!");
    send_message(&knights[1], &knights[2], "Sir Gawain, I have a most urgent proposal involving our gold!");
    send_message(&knights[2], &knights[0], "Free apples for all knights, come gather while they last!");

    // The knights filter their messages to catch any spam
    filter_messages(&knights[1]);
    filter_messages(&knights[2]);
    filter_messages(&knights[0]);

    // Warriors journey ends
    return 0;
}