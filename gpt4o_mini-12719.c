//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: relaxed
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256

const char *spam_keywords[] = {
    "winner",
    "free",
    "money",
    "prize",
    "urgent",
    "offer",
    "click",
    "buy now",
    "subscribe",
    "limited time",
    NULL
};

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

bool is_spam(const char *message) {
    char lower_message[MAX_LENGTH];
    strncpy(lower_message, message, MAX_LENGTH);
    lower_message[MAX_LENGTH - 1] = '\0'; // Ensure null termination
    to_lowercase(lower_message);
    
    for (const char **keyword = spam_keywords; *keyword != NULL; keyword++) {
        if (strstr(lower_message, *keyword) != NULL) {
            return true;
        }
    }
    return false;
}

void display_message(const char *message, bool spam) {
    if (spam) {
        printf("SPAM: %s\n", message);
    } else {
        printf("NOT SPAM: %s\n", message);
    }
}

void check_messages(const char messages[][MAX_LENGTH], int count) {
    for (int i = 0; i < count; i++) {
        bool spam = is_spam(messages[i]);
        display_message(messages[i], spam);
    }
}

int main() {
    char messages[MAX_MESSAGES][MAX_LENGTH];
    int message_count = 0;

    printf("Welcome to the C Spam Detection System!\n");
    printf("Enter your messages (type 'exit' to stop):\n");

    while (message_count < MAX_MESSAGES) {
        printf("Message %d: ", message_count + 1);
        fgets(messages[message_count], MAX_LENGTH, stdin);
        messages[message_count][strcspn(messages[message_count], "\n")] = '\0'; // Remove newline

        if (strcmp(messages[message_count], "exit") == 0) {
            break;
        }

        message_count++;
    }

    printf("\nChecking your messages...\n");
    check_messages(messages, message_count);

    printf("Thank you for using the C Spam Detection System! Have a nice day!\n");

    return 0;
}