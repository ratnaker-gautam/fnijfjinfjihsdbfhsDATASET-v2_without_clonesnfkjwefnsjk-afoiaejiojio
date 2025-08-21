//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: enthusiastic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_INPUT_SIZE 256
#define SPAM_KEYWORDS 10

const char *spam_list[SPAM_KEYWORDS] = {
    "free",
    "win",
    "winner",
    "prize",
    "cash",
    "click here",
    "subscribe",
    "limited time",
    "urgent",
    "offer"
};

bool contains_spam(const char *input) {
    for (int i = 0; i < SPAM_KEYWORDS; i++) {
        if (strstr(input, spam_list[i]) != NULL) {
            return true;
        }
    }
    return false;
}

void handle_spam_detection(const char *input) {
    if (contains_spam(input)) {
        printf("\n🚨 Spam Alert! The message contains potential spam keywords! 🚨\n");
        
        for (int i = 0; i < SPAM_KEYWORDS; i++) {
            if (strstr(input, spam_list[i]) != NULL) {
                printf("⚠️ Detected Spam Keyword: \"%s\"\n", spam_list[i]);
            }
        }
    } else {
        printf("\n✅ The message seems clean! No spam detected.\n");
    }
}

int main() {
    char input[MAX_INPUT_SIZE];

    printf("🎉 Welcome to the Spam Detection System! 🎉\n");
    printf("Please enter a message below (type 'exit' to quit):\n");

    while (true) {
        printf("> ");
        fgets(input, MAX_INPUT_SIZE, stdin);
        
        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            printf("👋 Thank you for using the Spam Detection System! Bye!\n");
            break;
        }

        handle_spam_detection(input);
    }
    
    return 0;
}