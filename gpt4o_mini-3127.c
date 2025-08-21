//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256

const char *spam_keywords[] = {
    "win", "free", "money", "winner", "prize", "click", "buy now", 
    "urgent", "act now", "limited time", "win big", "risk-free"
};

int isSpam(const char *message) {
    int spam_count = 0;
    char *token;
    char message_copy[MAX_LENGTH];

    // Convert message to lowercase for uniformity
    for (int i = 0; message[i]; i++) {
        message_copy[i] = tolower(message[i]);
    }
    message_copy[strlen(message)] = '\0'; // Null-terminate the string

    // Tokenize the message by spaces
    token = strtok(message_copy, " ");
    while (token != NULL) {
        for (int i = 0; i < sizeof(spam_keywords) / sizeof(spam_keywords[0]); i++) {
            if (strcmp(token, spam_keywords[i]) == 0) {
                spam_count++;
            }
        }
        token = strtok(NULL, " ");
    }

    return spam_count > 2; // Considering it spam if more than 2 keywords are found
}

void trimWhitespace(char *str) {
    char *end;

    while (isspace((unsigned char)*str)) str++;

    if (*str == 0) return;

    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;

    end[1] = '\0';
}

void analyzeMessages(char messages[MAX_MESSAGES][MAX_LENGTH], int count) {
    for (int i = 0; i < count; i++) {
        trimWhitespace(messages[i]);
        if (isSpam(messages[i])) {
            printf("Message %d: SPAM detected --> \"%s\"\n", i + 1, messages[i]);
        } else {
            printf("Message %d: Not SPAM --> \"%s\"\n", i + 1, messages[i]);
        }
    }
}

int main() {
    char messages[MAX_MESSAGES][MAX_LENGTH];
    int count = 0;

    printf("Welcome to the Simple Spam Detection System!\n");
    printf("Please enter up to %d messages (type 'exit' to finish):\n", MAX_MESSAGES);

    while (count < MAX_MESSAGES) {
        printf("Enter message %d: ", count + 1);
        fgets(messages[count], MAX_LENGTH, stdin);

        // Remove newline character from input
        messages[count][strcspn(messages[count], "\n")] = 0;

        if (strcmp(messages[count], "exit") == 0) {
            break;
        }
        count++;
    }

    analyzeMessages(messages, count);
    
    printf("Thank you for using the Spam Detection System!\n");

    return 0;
}