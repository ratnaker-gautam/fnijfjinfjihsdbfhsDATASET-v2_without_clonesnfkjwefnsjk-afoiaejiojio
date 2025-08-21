//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256

void print_in_love(char *message) {
    printf("❤️ Message Received: %s ❤️\n", message);
}

bool is_spam(char *message) {
    const char *spam_keywords[] = {
        "free", "winner", "cash", "prize", "claim", 
        "subscribe", "click here", "buy now", 
        "buy today", "discount", "offer", "act now"
    };
    for (int i = 0; i < sizeof(spam_keywords) / sizeof(spam_keywords[0]); i++) {
        if (strstr(message, spam_keywords[i]) != NULL) {
            return true;
        }
    }
    return false;
}

void love_letter_filter(char messages[][MAX_LENGTH], int count) {
    printf("💌 Filtering Love Letters 💌\n");
    for (int i = 0; i < count; i++) {
        if (is_spam(messages[i])) {
            printf("🚫 Spam Detected: %s\n", messages[i]);
        } else {
            print_in_love(messages[i]);
        }
    }
}

void accept_a_love_message(char messages[][MAX_LENGTH], int *count) {
    char temp_message[MAX_LENGTH];
    
    printf("🌹 Enter your love message (type 'exit' to finish):\n");
    
    while (*count < MAX_MESSAGES) {
        fgets(temp_message, MAX_LENGTH, stdin);
        temp_message[strcspn(temp_message, "\n")] = 0; // remove newline
        
        if (strcmp(temp_message, "exit") == 0) {
            break;
        }
        
        strcpy(messages[*count], temp_message);
        (*count)++;
    }
}

int main() {
    char love_messages[MAX_MESSAGES][MAX_LENGTH];
    int message_count = 0;

    printf("✨ Welcome to the Love Letter Spam Detection System! ✨\n");

    accept_a_love_message(love_messages, &message_count);
    
    love_letter_filter(love_messages, message_count);

    printf("💞 Thank you for sharing your beautiful love messages! 💞\n");
    return 0;
}