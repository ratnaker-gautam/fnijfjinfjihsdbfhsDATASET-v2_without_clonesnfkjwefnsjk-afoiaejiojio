//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MESSAGES 1000
#define MAX_LENGTH 256
#define SPAM_THRESHOLD 5
#define SUSPICIOUS_TERMS 10
#define SUSPICIOUS_TERM_LENGTH 20

char *suspicious_terms[SUSPICIOUS_TERMS] = {
    "buy now", "free", "click here", "limited time", 
    "urgent", "exclusive deal", "winner", "money back", 
    "risk-free", "guarantee"
};

typedef struct {
    char messages[MAX_MESSAGES][MAX_LENGTH];
    int count;
} MessageLog;

void init_message_log(MessageLog *log) {
    log->count = 0;
}

void add_message(MessageLog *log, const char *message) {
    if (log->count < MAX_MESSAGES) {
        strncpy(log->messages[log->count], message, MAX_LENGTH);
        log->messages[log->count][MAX_LENGTH - 1] = '\0'; // Ensure null termination
        log->count++;
    } else {
        printf("Message log is full! Unable to add message.\n");
    }
}

int is_suspicious(const char *message) {
    int match_count = 0;
    
    // Check for each suspicious term
    for (int i = 0; i < SUSPICIOUS_TERMS; i++) {
        if (strstr(message, suspicious_terms[i]) != NULL) {
            match_count++;
            printf("Suspicious term found: \"%s\" in message: \"%s\"\n", suspicious_terms[i], message);
        }
    }
    
    return match_count >= SPAM_THRESHOLD;
}

void display_summary(MessageLog *log) {
    printf("\nMessage Summary:\n");
    for (int i = 0; i < log->count; i++) {
        printf("Message %d: %s\n", i + 1, log->messages[i]);
    }
}

void check_for_spam(MessageLog *log) {
    printf("\nScanning messages for spam...\n");
    for (int i = 0; i < log->count; i++) {
        if (is_suspicious(log->messages[i])) {
            printf("WARNING: Message %d flagged as SPAM!\n", i + 1);
        } else {
            printf("Message %d is safe.\n", i + 1);
        }
    }
}

int main() {
    MessageLog log;
    char message[MAX_LENGTH];
    
    init_message_log(&log);
    
    printf("Welcome to the paranoid Spam Detection System!\n");
    printf("Type your messages (type 'exit' to stop):\n");

    while (1) {
        printf("> ");
        fgets(message, MAX_LENGTH, stdin);
        message[strcspn(message, "\n")] = 0; // Remove newline character
        
        if (strcmp(message, "exit") == 0) {
            break;
        }

        add_message(&log, message);
    }

    display_summary(&log);
    check_for_spam(&log);
    
    printf("Thank you for using the paranoid Spam Detection System. Stay vigilant!\n");
    
    return 0;
}