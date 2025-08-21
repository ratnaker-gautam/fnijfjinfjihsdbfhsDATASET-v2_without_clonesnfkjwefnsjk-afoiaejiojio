//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: curious
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_MESSAGES 100
#define MESSAGE_LENGTH 256

// Define spam keywords
const char *spam_keywords[] = {
    "free", "win", "winner", "money", "cash", 
    "click here", "call now", "limited time", "urgent", 
    "risk-free", "buy now", "guarantee", NULL
};

// Function to normalize strings (lowercase)
void normalize_string(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to check if a message is spam
int is_spam(const char *message) {
    for (int i = 0; spam_keywords[i] != NULL; i++) {
        if (strstr(message, spam_keywords[i]) != NULL) {
            return 1; // Message is spam
        }
    }
    return 0; // Message is not spam
}

// Function to analyze messages
void analyze_messages(char messages[][MESSAGE_LENGTH], int count) {
    printf("\nAnalyzing messages...\n");
    for (int i = 0; i < count; i++) {
        char normalized_message[MESSAGE_LENGTH];
        strcpy(normalized_message, messages[i]);
        normalize_string(normalized_message);

        printf("Message %d: \"%s\"\n", i + 1, messages[i]);
        if (is_spam(normalized_message)) {
            printf("-> Ah-ha! This seems like a SPAM! 🛑\n");
        } else {
            printf("-> This message appears to be safe. 👍\n");
        }
        printf("\n...");
    }
}

int main() {
    char messages[MAX_MESSAGES][MESSAGE_LENGTH];
    int count = 0;

    printf("Welcome to the Curious C Spam Detection System! 🤖\n");
    printf("Enter messages (type 'STOP' to finish):\n");

    while (count < MAX_MESSAGES) {
        printf("Message %d: ", count + 1);
        fgets(messages[count], MESSAGE_LENGTH, stdin);
        
        // Remove newline character at the end of the string
        messages[count][strcspn(messages[count], "\n")] = 0;

        if (strcmp(messages[count], "STOP") == 0) {
            break;
        }
        
        count++;
    }

    if (count == 0) {
        printf("No messages entered! Let's try again, shall we? 🎉\n");
    } else {
        analyze_messages(messages, count);
    }

    printf("Thank you for using the Curious C Spam Detection System! 🥳\n");
    return 0;
}