//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: energetic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256

// Function prototypes
void toLowerCase(char *str);
int isSpam(const char *message);
void logSpamMessage(const char *message, int index);
void printSpamReport(int spamCount, int totalMessages);
void clearSpamLog();

// Structure to hold messages
typedef struct {
    char messages[MAX_MESSAGES][MAX_LENGTH];
    int count;
} MessageStore;

// Main function
int main() {
    MessageStore store = { .count = 0 };
    char input[MAX_LENGTH];
    int spamCount = 0;

    printf("🚀 Welcome to the C Spam Detection System! 🚀\n");
    printf("Type your messages below. Type 'exit' to finish.\n\n");

    while (1) {
        printf("Enter message (%d/%d): ", store.count + 1, MAX_MESSAGES);
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        // Exit condition
        if (strcmp(input, "exit") == 0) {
            break;
        }
        
        // Check if we can store more messages
        if (store.count < MAX_MESSAGES) {
            strcpy(store.messages[store.count], input);
            printf("🔔 Message stored! 🔔\n");
            if (isSpam(input)) {
                logSpamMessage(input, store.count);
                spamCount++;
            }
            store.count++;
        } else {
            printf("🚨 Message limit reached! Please exit or clear the log. 🚨\n");
            break;
        }
    }

    printSpamReport(spamCount, store.count);

    return 0;
}

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

// Function to determine if a message is spam
int isSpam(const char *message) {
    const char *spamKeywords[] = {
        "free", "winner", "money", "urgent", "call now", "limited time",
        "exclusive", "offer", "click here", "act now"
    };
    const int keywordCount = sizeof(spamKeywords) / sizeof(spamKeywords[0]);

    for (int i = 0; i < keywordCount; i++) {
        if (strstr(message, spamKeywords[i]) != NULL) {
            return 1; // Message is identified as spam
        }
    }
    return 0; // Message is not spam
}

// Function to log spam messages
void logSpamMessage(const char *message, int index) {
    FILE *fp = fopen("spam_log.txt", "a");
    if (fp != NULL) {
        fprintf(fp, "Spam Message %d: %s\n", index + 1, message);
        fclose(fp);
        printf("⚠️ Logged spam message: \"%s\" ⚠️\n", message);
    } else {
        perror("Error opening spam log file");
    }
}

// Function to print a final spam report
void printSpamReport(int spamCount, int totalMessages) {
    printf("\n📝 Spam Detection Report 📝\n");
    printf("Total messages analyzed: %d\n", totalMessages);
    printf("Detected spam messages: %d\n", spamCount);
    
    if (spamCount > 0) {
        printf("📂 Check 'spam_log.txt' for details on spam messages! 📂\n");
    } else {
        printf("🎉 No spam messages detected! 🎉\n");
    }
}

// Function to clear the spam log (optional)
void clearSpamLog() {
    FILE *fp = fopen("spam_log.txt", "w");
    if (fp != NULL) {
        fclose(fp);
        printf("🗑️ Spam log cleared! 🗑️\n");
    } else {
        perror("Error clearing spam log file");
    }
}