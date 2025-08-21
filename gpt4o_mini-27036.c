//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: lively
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256

typedef struct {
    char messages[MAX_MESSAGES][MAX_LENGTH];
    int count;
} SpamDetectionSystem;

// Function declarations
void addMessage(SpamDetectionSystem *system, const char *message);
void displayMessages(const SpamDetectionSystem *system);
int isSpam(const char *message);
void categorizeMessages(SpamDetectionSystem *system);

int main() {
    SpamDetectionSystem system;
    system.count = 0;

    char input[MAX_LENGTH];

    printf("🎉 Welcome to the Spam Detection System! 🎉\n");
    printf("You can enter up to %d messages. Type 'exit' to finish.\n", MAX_MESSAGES);

    // Input loop for messages
    while (1) {
        printf("Enter your message: ");
        fgets(input, MAX_LENGTH, stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        if (strcmp(input, "exit") == 0) {
            break; // Exit when user types 'exit'
        }

        if (system.count < MAX_MESSAGES) {
            addMessage(&system, input);
        } else {
            printf("🚫 Maximum message limit reached! Can't add more messages.\n");
        }
    }

    // Categorize and display messages
    categorizeMessages(&system);

    return 0;
}

void addMessage(SpamDetectionSystem *system, const char *message) {
    strcpy(system->messages[system->count], message);
    system->count++;
    printf("✅ Message added: '%s'\n", message);
}

void displayMessages(const SpamDetectionSystem *system) {
    printf("\n📜 Displaying all received messages:\n");
    for (int i = 0; i < system->count; i++) {
        printf("%d: %s\n", i + 1, system->messages[i]);
    }
}

int isSpam(const char *message) {
    // Simple keyword check for spam
    const char *spamKeywords[] = {"buy", "free", "money", "click", "subscribe", "offer", NULL};
    for (int i = 0; spamKeywords[i] != NULL; i++) {
        if (strstr(message, spamKeywords[i]) != NULL) {
            return 1; // Spam detected
        }
    }
    return 0; // Not spam
}

void categorizeMessages(SpamDetectionSystem *system) {
    printf("\n🔎 Analyzing messages and categorizing...\n");
    displayMessages(system);

    printf("\n🛑 Spam Messages Detected:\n");
    for (int i = 0; i < system->count; i++) {
        if (isSpam(system->messages[i])) {
            printf("⚠️ %d: %s\n", i + 1, system->messages[i]);
        }
    }

    printf("\n📄 Non-Spam Messages:\n");
    for (int i = 0; i < system->count; i++) {
        if (!isSpam(system->messages[i])) {
            printf("✅ %d: %s\n", i + 1, system->messages[i]);
        }
    }
    
    printf("\n🎉 Thank you for using the Spam Detection System! Have a great day! 🎉\n");
}