//MISTRAL-7B DATASET v1.0 Category: Spam Detection System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <regex.h>

// Define a structure to store the spam keywords
typedef struct {
    char *keyword;
    size_t keyword_len;
} SpamKeyword;

// Function to check if a message contains a specific keyword
int contains_keyword(const char *message, SpamKeyword keyword) {
    size_t message_len = strlen(message);
    return message_len - keyword.keyword_len >= 0 &&
           strncmp(message, keyword.keyword, keyword.keyword_len) == 0;
}

// Function to validate an email address
int is_valid_email(const char *email) {
    // Regular expression pattern for a valid email address
    const char *pattern = "^[\\w!#$%&'*+/=?`{|}~^-]+(?:\\.[\\w!#$%&'*+/=?`{|}~^-]+)*@(?:[a-zA-Z0-9-]+\\.)+[a-zA-Z]{2,6}$";
    regmatch_t match;

    if (regexec(&(regex_t){0}, email, 1, &match, REG_NEWLINE|REG_EXTENDED) != 0)
        return 0;

    return 1;
}

// Function to check if a message is spam based on the given rules
int is_spam(const char *message, const SpamKeyword *keywords, size_t num_keywords) {
    int contains_keyword_flag = 0;

    for (size_t i = 0; i < num_keywords; i++) {
        if (contains_keyword(message, keywords[i])) {
            contains_keyword_flag = 1;
            break;
        }
    }

    // Check for suspicious links
    // ...

    // Check for too many special characters
    // ...

    // If no spam keywords are found and the sender is known, consider the message as not spam
    return contains_keyword_flag || !is_valid_email(strtok(strchr(message, '<'), "><") + 1);
}

int main() {
    // Initialize the list of spam keywords
    SpamKeyword keywords[] = {
        {"viagra", 6},
        {"cialis", 6},
        {"levitra", 6},
        {"porn", 4},
        {"money", 5},
        {"free", 4},
        {"win", 3},
        {"lottery", 7}
    };

    size_t num_keywords = sizeof(keywords) / sizeof(keywords[0]);

    // Read messages from standard input
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (is_spam(line, keywords, num_keywords)) {
            printf("Spam detected: %s\n", line);
            continue;
        }

        // Print the non-spam message
        printf("Message received: %s", line);
    }

    return 0;
}