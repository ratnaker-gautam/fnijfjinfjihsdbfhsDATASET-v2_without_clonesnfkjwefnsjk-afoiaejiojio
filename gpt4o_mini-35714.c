//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256

typedef struct {
    char content[MAX_LENGTH];
    char timestamp[20]; // Format: YYYY-MM-DD HH:MM:SS
} Message;

typedef struct {
    Message messages[MAX_MESSAGES];
    int count;
} MessageLog;

void current_time(char* buffer) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(buffer, 20, "%Y-%m-%d %H:%M:%S", t);
}

void add_message(MessageLog* log, const char* message) {
    if (log->count >= MAX_MESSAGES) {
        printf("Message log is full. Consider cleaning old messages.\n");
        return;
    }
    strcpy(log->messages[log->count].content, message);
    current_time(log->messages[log->count].timestamp);
    log->count++;
}

int is_spam(const char* message) {
    const char* spam_keywords[] = {
        "free", "win", "winner", "guarantee", 
        "urgent", "click here", "limited time", 
        "money back", "risk-free", "act now"
    };
    const int spam_terms = sizeof(spam_keywords) / sizeof(spam_keywords[0]);

    for (int i = 0; i < spam_terms; i++) {
        if (strstr(message, spam_keywords[i]) != NULL) {
            return 1; // Spam detected
        }
    }
    return 0; // No spam
}

void print_spam_report(MessageLog* log) {
    printf("\n--- Spam Report ---\n");
    for (int i = 0; i < log->count; i++) {
        if (is_spam(log->messages[i].content)) {
            printf("Spam detected! [Time: %s] - Message: %s\n",
                   log->messages[i].timestamp, log->messages[i].content);
        }
    }
    printf("-------------------\n");
}

void clean_old_messages(MessageLog* log) {
    printf("Cleaning old messages...\n");
    log->count = 0; // Resetting message log
}

void display_menu() {
    printf("\nCyberpunk Spam Detection System\n");
    printf("1. Add Message\n");
    printf("2. Print Spam Report\n");
    printf("3. Clean Old Messages\n");
    printf("4. Exit\n");
}

int main() {
    MessageLog log;
    log.count = 0;
    
    while (1) {
        display_menu();
        int choice;
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // Consume newline character

        switch (choice) {
            case 1: {
                char message[MAX_LENGTH];
                printf("Enter message: ");
                fgets(message, MAX_LENGTH, stdin);
                message[strcspn(message, "\n")] = 0; // Remove newline
                add_message(&log, message);
                break;
            }
            case 2:
                print_spam_report(&log);
                break;
            case 3:
                clean_old_messages(&log);
                break;
            case 4:
                printf("Shutting down... Until next time, stay vigilant in the neon shadows.\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
        sleep(1); // Adding a short delay for effect
    }

    return 0;
}