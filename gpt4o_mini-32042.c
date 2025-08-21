//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: automated
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256

const char *SPAM_KEYWORDS[] = {
    "free", "earn money", "click here", "subscribe", "buy now", 
    "limited time", "discount", "winner", "cash bonus", "risk-free"
};
const int SPAM_KEYWORDS_COUNT = sizeof(SPAM_KEYWORDS) / sizeof(SPAM_KEYWORDS[0]);

typedef struct {
    char message[MAX_LENGTH];
    int spam_score;
} Message;

void initialize_messages(Message messages[], int count) {
    for (int i = 0; i < count; i++) {
        messages[i].spam_score = 0;
        snprintf(messages[i].message, MAX_LENGTH, "Sample Message %d", i + 1);
    }
}

void detect_spam(Message *msg) {
    for (int i = 0; i < SPAM_KEYWORDS_COUNT; i++) {
        if (strstr(msg->message, SPAM_KEYWORDS[i]) != NULL) {
            msg->spam_score++;
        }
    }
}

bool is_spam(Message *msg) {
    return msg->spam_score > 2; // A simple threshold for spam detection
}

void print_message(const Message *msg) {
    printf("Message: %s\n", msg->message);
    printf("Spam Score: %d\n", msg->spam_score);
    if (is_spam(msg)) {
        printf("Status: SPAM!\n\n");
    } else {
        printf("Status: Not Spam.\n\n");
    }
}

void evaluate_messages(Message messages[], int count) {
    for (int i = 0; i < count; i++) {
        detect_spam(&messages[i]);
        print_message(&messages[i]);
    }
}

void prepare_custom_messages(Message messages[], int count) {
    // Fill messages with custom spam-like and normal messages
    snprintf(messages[0].message, MAX_LENGTH, "You can earn money fast! Click here.");
    snprintf(messages[1].message, MAX_LENGTH, "Limited time offer! Buy now!");
    snprintf(messages[2].message, MAX_LENGTH, "Get a cash bonus for free!");
    snprintf(messages[3].message, MAX_LENGTH, "How to improve your career?");
    snprintf(messages[4].message, MAX_LENGTH, "Join our risk-free trial.");
    snprintf(messages[5].message, MAX_LENGTH, "Exclusive discount on your favorite products.");
    snprintf(messages[6].message, MAX_LENGTH, "Your entry has been selected! Claim your prize.");
    snprintf(messages[7].message, MAX_LENGTH, "Enjoy a great day with family.");    
}

int main() {
    Message messages[MAX_MESSAGES];
    int total_messages = 8; // Total custom messages

    // Initialize messages with sample values
    initialize_messages(messages, total_messages);
    
    // Prepare custom messages for spam detection
    prepare_custom_messages(messages, total_messages);

    // Evaluate the messages for spam detection
    evaluate_messages(messages, total_messages);

    return 0;
}