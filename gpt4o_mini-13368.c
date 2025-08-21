//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256

char* messages[MAX_MESSAGES];
int messageCount = 0;

void addMessage(const char* msg) {
    if (messageCount < MAX_MESSAGES) {
        messages[messageCount] = strdup(msg);
        messageCount++;
    } else {
        printf("Alas! The message scroll is full, we cannot add yet another tale of woe.\n");
    }
}

int isSpam(char *msg) {
    // Let's conduct our noble inquiries
    char *spamWords[] = {"free", "win", "click", "buy now", "urgent"};
    int spamCount = 0;
    
    // For each whisper that roams in our digital Verona
    for (int i = 0; i < 5; i++) {
        if (strstr(msg, spamWords[i]) != NULL) {
            spamCount++;
        }
    }
    
    return spamCount > 1; // If two or more, then 'tis a spam!
}

void checkMessages() {
    printf("Enter, ye modern-day poets! Let us inspect the scroll of messages...\n");
    for (int i = 0; i < messageCount; i++) {
        printf("Message %d: \"%s\"\n", i + 1, messages[i]);
        if (isSpam(messages[i])) {
            printf("Lo! This message be deemed 'Spam', banished henceforth!\n");
        } else {
            printf("This message is pure, free from the treachery of Spam!\n");
        }
    }
}

void cleanup() {
    // Free the memory allocated for messages
    for (int i = 0; i < messageCount; i++) {
        free(messages[i]);
    }
}

int main() {
    printf("Welcome, gentle users, to our Spam Detection System, in a format fair!\n");
    char input[MAX_LENGTH];

    while (1) {
        printf("Enter thy message (or type 'exit' to leave this realm): ");
        fgets(input, sizeof(input), stdin);
        
        // Remove the newline character from input
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            printf("Farewell, noble souls! Until we meet again...\n");
            break;
        }
        addMessage(input);
    }

    checkMessages();
    cleanup();
    
    return 0;
}