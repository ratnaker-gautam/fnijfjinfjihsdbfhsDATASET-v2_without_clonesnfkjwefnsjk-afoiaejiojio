//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: immersive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256

typedef struct {
    char messages[MAX_MESSAGES][MAX_LENGTH];
    int count;
} MessageManager;

void initialize(MessageManager *manager) {
    manager->count = 0;
}

void addMessage(MessageManager *manager, const char *message) {
    if (manager->count < MAX_MESSAGES) {
        strcpy(manager->messages[manager->count], message);
        manager->count++;
    } else {
        printf("Message log is full! Cannot add new messages.\n");
    }
}

int isSpam(const char *message) {
    const char *spamKeywords[] = {"free", "win", "winner", "cash", "prize", "click", "urgent", "offer", NULL};
    const char *p;

    for (int i = 0; spamKeywords[i] != NULL; i++) {
        p = strstr(message, spamKeywords[i]);
        if (p != NULL) {
            return 1; // Spam detected
        }
    }
    return 0; // No spam detected
}

void processMessages(MessageManager *manager) {
    for (int i = 0; i < manager->count; i++) {
        if (isSpam(manager->messages[i])) {
            printf("SPAM ALERT: %s\n", manager->messages[i]);
        } else {
            printf("Message: %s\n", manager->messages[i]);
        }
    }
}

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

void getInputMessages(MessageManager *manager) {
    char input[MAX_LENGTH];
    printf("Enter messages (type 'exit' to finish):\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_LENGTH, stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        if (strcmp(input, "exit") == 0) {
            break;
        }

        toLowerCase(input); // Convert input to lower case for better spam detection
        addMessage(manager, input);
    }
}

int main() {
    MessageManager manager;
    initialize(&manager);
    
    getInputMessages(&manager);
    processMessages(&manager);
    
    return 0;
}