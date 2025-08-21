//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: relaxed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256

typedef struct {
    char sender[MAX_LENGTH];
    char message[MAX_LENGTH];
} Message;

int is_spam(const char *message) {
    // List of spam keywords
    const char *spam_keywords[] = {
        "win", "free", "prize", "cash", "click here", "hot", "deal", "urgent"
    };
    int num_keywords = sizeof(spam_keywords) / sizeof(spam_keywords[0]);

    for (int i = 0; i < num_keywords; i++) {
        if (strstr(message, spam_keywords[i]) != NULL) {
            return 1; // Found a spam keyword
        }
    }
    return 0;
}

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

void log_message(const Message *msg, FILE *log_file) {
    fprintf(log_file, "Sender: %s\nMessage: %s\n\n", msg->sender, msg->message);
}

void process_messages(Message *messages, int num_messages) {
    FILE *log_file = fopen("spam_log.txt", "a");
    if (log_file == NULL) {
        perror("Failed to open log file");
        return;
    }

    for (int i = 0; i < num_messages; i++) {
        char message_copy[MAX_LENGTH];
        strncpy(message_copy, messages[i].message, MAX_LENGTH);
        to_lowercase(message_copy);

        if (is_spam(message_copy)) {
            printf("Spam detected from %s: %s\n", messages[i].sender, messages[i].message);
            log_message(&messages[i], log_file);
        } else {
            printf("Message from %s is safe: %s\n", messages[i].sender, messages[i].message);
        }
    }

    fclose(log_file);
}

int main() {
    Message messages[MAX_MESSAGES];
    int num_messages = 0;

    // Simulated input messages (you could modify this part to allow user input)
    strcpy(messages[0].sender, "john@example.com");
    strcpy(messages[0].message, "Congratulations! You win a free trip to the Bahamas!");
    
    strcpy(messages[1].sender, "jane@example.com");
    strcpy(messages[1].message, "Hello there, how are you?");
    
    strcpy(messages[2].sender, "spam@example.com");
    strcpy(messages[2].message, "Urgent! Click here to claim your cash prize!");

    num_messages = 3; // We have 3 messages to process

    printf("Starting spam detection...\n");
    process_messages(messages, num_messages);
    printf("Spam detection completed. Check spam_log.txt for logs.\n");

    return 0;
}