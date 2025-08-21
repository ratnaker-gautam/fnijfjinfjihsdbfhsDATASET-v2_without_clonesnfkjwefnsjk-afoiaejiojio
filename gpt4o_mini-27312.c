//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: creative
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256
#define SPAM_KEYWORDS 5

const char* spam_keywords[SPAM_KEYWORDS] = {
    "buy now",
    "free",
    "click here",
    "limited time",
    "winner"
};

bool is_spam(const char* message) {
    for (int i = 0; i < SPAM_KEYWORDS; i++) {
        if (strstr(message, spam_keywords[i]) != NULL) {
            return true;
        }
    }
    return false;
}

void display_welcome_message() {
    printf("Welcome to the Spam Detection System!\n");
    printf("Type a message below to check if it's spam.\n");
    printf("Type 'exit' to quit the program.\n");
    printf("---------------------------------------\n");
}

void check_messages() {
    char messages[MAX_MESSAGES][MAX_LENGTH];
    int count = 0;

    while (true) {
        printf("Enter message #%d (or type 'exit' to quit): ", count + 1);
        fgets(messages[count], MAX_LENGTH, stdin);

        // Remove the newline character
        messages[count][strcspn(messages[count], "\n")] = 0; 

        if (strcmp(messages[count], "exit") == 0) {
            break;
        }

        if (is_spam(messages[count])) {
            printf("Message #%d: \"%.100s\" - SPAM detected! 🚫\n", count + 1, messages[count]);
        } else {
            printf("Message #%d: \"%.100s\" - This is NOT SPAM. ✅\n", count + 1, messages[count]);
        }

        count++;
        if (count >= MAX_MESSAGES) {
            printf("Maximum message limit reached.\n");
            break;
        }
    }
}

int main() {
    display_welcome_message();
    check_messages();
    printf("Thank you for using the Spam Detection System! Goodbye! 👋\n");
    return 0;
}