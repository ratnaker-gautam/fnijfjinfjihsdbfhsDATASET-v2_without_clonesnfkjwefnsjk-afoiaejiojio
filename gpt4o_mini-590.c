//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_MESSAGES 100
#define MAX_LENGTH 256

const char *spam_keywords[] = {
    "win", "free", "click", "guarantee", "offer",
    "winner", "money", "cash", "urgent", "buy"
};

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

bool contains_spam_keyword(const char *message) {
    for (int i = 0; i < sizeof(spam_keywords) / sizeof(spam_keywords[0]); i++) {
        if (strstr(message, spam_keywords[i]) != NULL) {
            return true;
        }
    }
    return false;
}

bool is_spam_message(const char *message) {
    int uppercase_count = 0;
    int repeated_count = 0;
    char last_char = '\0';

    for (int i = 0; message[i] != '\0'; i++) {
        if (isupper(message[i])) {
            uppercase_count++;
        }
        if (message[i] == last_char) {
            repeated_count++;
        }
        last_char = message[i];
    }

    // Check conditions for spam
    if (uppercase_count > 10 || repeated_count > 3 || contains_spam_keyword(message)) {
        return true;
    }
    
    return false;
}

void analyze_messages(char messages[MAX_MESSAGES][MAX_LENGTH], int count) {
    printf("Sherlock Holmes: Analyzing the messages...\n");
    for (int i = 0; i < count; i++) {
        printf("Message %d: \"%s\"\n", i + 1, messages[i]);
        if (is_spam_message(messages[i])) {
            printf("   --> Conclusion: This message is likely spam!\n");
        } else {
            printf("   --> Conclusion: This message seems legitimate.\n");
        }
    }
}

int main() {
    char messages[MAX_MESSAGES][MAX_LENGTH];
    int count = 0;

    printf("Sherlock Holmes: Please enter messages for analysis (type 'exit' to finish):\n");

    while (count < MAX_MESSAGES) {
        printf("Enter message %d: ", count + 1);
        fgets(messages[count], MAX_LENGTH, stdin);
        // Remove trailing newline character
        messages[count][strcspn(messages[count], "\n")] = 0; 

        if (strcmp(messages[count], "exit") == 0) {
            break;
        }

        count++;
    }

    analyze_messages(messages, count);
    printf("Sherlock Holmes: Investigation complete! Until the next case...\n");

    return 0;
}