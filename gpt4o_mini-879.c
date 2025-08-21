//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_MSG_LEN 256
#define MAX_SPAM_WORDS 10
#define MAX_MSGS 100

// Function to check if a message contains any spam words
bool contains_spam(const char *message, const char *spam_words[], int spam_count) {
    for (int i = 0; i < spam_count; i++) {
        if (strstr(message, spam_words[i]) != NULL) {
            return true;
        }
    }
    return false;
}

// Function to read messages from a file
int read_messages(const char *filename, char messages[MAX_MSGS][MAX_MSG_LEN]) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return -1;
    }

    int msg_count = 0;
    while (fgets(messages[msg_count], MAX_MSG_LEN, file) && msg_count < MAX_MSGS) {
        // Remove newline character
        messages[msg_count][strcspn(messages[msg_count], "\n")] = 0;
        msg_count++;
    }

    fclose(file);
    return msg_count;
}

// Function to report spam messages
void report_spam(const char messages[MAX_MSGS][MAX_MSG_LEN], int total_msgs, const char *spam_words[], int spam_count) {
    printf("Spam Messages Detected:\n");
    for (int i = 0; i < total_msgs; i++) {
        if (contains_spam(messages[i], spam_words, spam_count)) {
            printf(" - %s\n", messages[i]);
        }
    }
}

// Main function
int main() {
    const char *spam_words[MAX_SPAM_WORDS] = {
        "winner", "free", "click here", "subscribe", "limited time",
        "act now", "urgent", "exclusive", "win", "money"
    };

    char messages[MAX_MSGS][MAX_MSG_LEN];
    int total_msgs = read_messages("messages.txt", messages);

    if (total_msgs < 0) {
        return 1; // Error occurred while reading the messages
    }

    report_spam(messages, total_msgs, spam_words, MAX_SPAM_WORDS);

    return 0;
}