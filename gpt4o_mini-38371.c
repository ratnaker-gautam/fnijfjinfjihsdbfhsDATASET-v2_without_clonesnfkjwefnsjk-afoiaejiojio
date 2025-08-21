//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: artistic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 1024
#define SPAM_TRIGGER_WORDS 5
#define NUM_SPAM_TRIGGERS 5

const char *spam_triggers[NUM_SPAM_TRIGGERS] = {
    "free",
    "winner",
    "money",
    "click",
    "offer"
};

typedef struct {
    int total_messages;
    int spam_messages;
} SpamCounter;

void to_lower_case(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int is_spam(const char *message, SpamCounter *counter) {
    int spam_score = 0;

    for (int i = 0; i < NUM_SPAM_TRIGGERS; i++) {
        if (strstr(message, spam_triggers[i]) != NULL) {
            spam_score++;
        }
    }

    counter->total_messages++;

    if (spam_score > SPAM_TRIGGER_WORDS) {
        counter->spam_messages++;
        return 1; // Message is spam
    }

    return 0; // Message is not spam
}

void print_spam_report(SpamCounter *counter) {
    printf("\n--- Spam Detection Report ---\n");
    printf("Total Messages Analyzed: %d\n", counter->total_messages);
    printf("Spam Messages Detected: %d\n", counter->spam_messages);
    printf("Spam Percentage: %.2f%%\n", 
           (counter->total_messages > 0) ? 
           ((double)counter->spam_messages / counter->total_messages) * 100 : 0);
    printf("-----------------------------\n");
}

void get_user_input(char *buffer) {
    printf("Enter your message (type 'exit' to quit): \n");
    fgets(buffer, MAX_INPUT_LENGTH, stdin);
    buffer[strcspn(buffer, "\n")] = 0; // Remove newline
}

int main() {
    char message[MAX_INPUT_LENGTH];
    SpamCounter counter = {0, 0};

    printf("Welcome to the Artistic C Spam Detection System!\n");
    printf("We shall dance through the words and find the spam!\n");
    printf("Feel free to enter your messages for analysis...\n\n");

    while (1) {
        get_user_input(message);
        if (strcmp(message, "exit") == 0) {
            break;
        }

        to_lower_case(message);
        if (is_spam(message, &counter)) {
            printf("The message you entered is considered SPAM!\n");
        } else {
            printf("The message you entered is CLEAN.\n");
        }
    }

    print_spam_report(&counter);
    printf("Thank you for using the Artistic C Spam Detection System!\n");
    return 0;
}