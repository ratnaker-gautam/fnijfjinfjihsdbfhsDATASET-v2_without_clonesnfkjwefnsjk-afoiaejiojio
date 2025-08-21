//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Our cheerful spam detector!
int is_spam(char *message) {
    // Count the exclamation marks and dollar signs.
    int exclamations = 0;
    int dollars = 0;
    for (int i = 0; message[i] != '\0'; i++) {
        if (message[i] == '!') {
            exclamations++;
        } else if (message[i] == '$') {
            dollars++;
        }
    }

    // Check if the message contains too many exclamation marks or dollar signs.
    if (exclamations > 3 || dollars > 2) {
        return 1; // It's probably spam.
    }

    // Check if the message contains any of these spammy words.
    char *spammy_words[] = {
        "free", "money", "win", "prize", "click here", "act now", "urgent", "limited time offer"
    };
    int num_spammy_words = sizeof(spammy_words) / sizeof(char *);
    for (int i = 0; i < num_spammy_words; i++) {
        if (strstr(message, spammy_words[i]) != NULL) {
            return 1; // It's probably spam.
        }
    }

    // Check if the message is all uppercase.
    int all_uppercase = 1;
    for (int i = 0; message[i] != '\0'; i++) {
        if (islower(message[i])) {
            all_uppercase = 0;
            break;
        }
    }
    if (all_uppercase) {
        return 1; // It's probably spam.
    }

    // Check if the message contains any suspicious characters.
    char *suspicious_characters[] = {
        "|", "/", "\\", "?", "*", "&", "#", "%", "^", "~", "`"
    };
    int num_suspicious_characters = sizeof(suspicious_characters) / sizeof(char *);
    for (int i = 0; i < num_suspicious_characters; i++) {
        if (strchr(message, suspicious_characters[i]) != NULL) {
            return 1; // It's probably spam.
        }
    }

    // If none of the above checks triggered, it's probably not spam.
    return 0;
}

int main() {
    // Get the message from the user.
    char message[1024];
    printf("Enter the message you want to check: ");
    fgets(message, sizeof(message), stdin);

    // Check if the message is spam.
    int is_spam_result = is_spam(message);

    // Print the result.
    if (is_spam_result) {
        printf("**WARNING: This message is probably spam!**\n");
    } else {
        printf("This message is probably not spam.\n");
    }

    return 0;
}