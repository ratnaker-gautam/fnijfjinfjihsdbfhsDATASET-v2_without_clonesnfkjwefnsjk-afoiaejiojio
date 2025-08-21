//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: energetic
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_MESSAGES 100
#define MESSAGE_LENGTH 256

// Function to convert a string to lowercase
void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to check if a message contains spammy words
bool is_spam(char *message) {
    char *spam_words[] = {
        "free",
        "win",
        "click here",
        "subscribe",
        "buy now",
        "limited time",
        "urgent",
        "winner",
        "money",
        "cash",
        "discount",
        "prize"
    };
    int spam_word_count = sizeof(spam_words) / sizeof(spam_words[0]);
    
    for (int i = 0; i < spam_word_count; i++) {
        if (strstr(message, spam_words[i]) != NULL) {
            return true; // Found a spam word!
        }
    }
    return false; // No spam words found.
}

// Function to check if a message is too short for consideration
bool is_message_too_short(char *message) {
    return strlen(message) < 10; // Any message shorter than 10 chars is considered too short
}

// Main function to process messages
int main() {
    char messages[MAX_MESSAGES][MESSAGE_LENGTH];
    int message_count = 0;

    printf("🚀 Welcome to the Spam Detection System! 🚀\n");
    printf("Input up to %d messages (type 'exit' to finish):\n", MAX_MESSAGES);

    // Loop to enter messages
    for (int i = 0; i < MAX_MESSAGES; i++) {
        printf("Message %d: ", i + 1);
        fgets(messages[i], MESSAGE_LENGTH, stdin);
        
        // Remove newline character from fgets
        messages[i][strcspn(messages[i], "\n")] = 0;

        // Break loop if user types "exit"
        if (strcmp(messages[i], "exit") == 0) {
            break;
        }

        message_count++;
    }

    printf("\n🎉 Analyzing messages for spam... 🎉\n");

    // Check each message for spam
    for (int i = 0; i < message_count; i++) {
        char temp_message[MESSAGE_LENGTH];
        strcpy(temp_message, messages[i]);
        to_lowercase(temp_message); // Convert to lowercase

        if (is_message_too_short(temp_message)) {
            printf("Message %d: Too short to analyze!\n", i + 1);
        } else if (is_spam(temp_message)) {
            printf("Message %d: 🚫 SPAM DETECTED! 🚫\n", i + 1);
        } else {
            printf("Message %d: ✅ No Spam Detected! ✅\n", i + 1);
        }
    }

    printf("\n🎊 Thank you for using the Spam Detection System! 🎊\n");
    return 0;
}