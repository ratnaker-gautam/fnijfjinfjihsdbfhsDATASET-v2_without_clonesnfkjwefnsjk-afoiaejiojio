//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MSG_LENGTH 256
#define SPAM_KEYWORDS_COUNT 5
#define SPAM_THRESHOLD 2

// A structure to hold spam keywords
typedef struct {
    char *keywords[SPAM_KEYWORDS_COUNT];
} SpamKeywords;

// Function prototypes
void initialize_spam_keywords(SpamKeywords *spam_keywords);
int count_spam_keywords(const char *message, SpamKeywords *spam_keywords);
void check_for_spam(const char *message, SpamKeywords *spam_keywords);
void to_lowercase(char *str);

// Main function
int main() {
    SpamKeywords spam_keywords;
    initialize_spam_keywords(&spam_keywords);

    char message[MAX_MSG_LENGTH];

    printf("Enter your message (max %d characters):\n", MAX_MSG_LENGTH - 1);
    fgets(message, MAX_MSG_LENGTH, stdin);
    message[strcspn(message, "\n")] = '\0'; // Remove newline character

    check_for_spam(message, &spam_keywords);
    
    return 0;
}

// This function initializes the spam keywords
void initialize_spam_keywords(SpamKeywords *spam_keywords) {
    spam_keywords->keywords[0] = "win";
    spam_keywords->keywords[1] = "free";
    spam_keywords->keywords[2] = "winner";
    spam_keywords->keywords[3] = "cash";
    spam_keywords->keywords[4] = "profit";
}

// This function counts how many spam keywords are in the given message
int count_spam_keywords(const char *message, SpamKeywords *spam_keywords) {
    int spam_count = 0;
    char temp_message[MAX_MSG_LENGTH];

    strcpy(temp_message, message);
    to_lowercase(temp_message);

    for (int i = 0; i < SPAM_KEYWORDS_COUNT; i++) {
        if (strstr(temp_message, spam_keywords->keywords[i]) != NULL) {
            spam_count++;
        }
    }

    return spam_count;
}

// This function checks if the message contains spam keywords and prints the result
void check_for_spam(const char *message, SpamKeywords *spam_keywords) {
    int spam_count = count_spam_keywords(message, spam_keywords);

    if (spam_count >= SPAM_THRESHOLD) {
        printf("Warning: Your message is classified as spam. Detected %d spam keywords.\n", spam_count);
    } else {
        printf("Your message is safe. Detected %d spam keywords.\n", spam_count);
    }
}

// Converts a string to lowercase
void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char) str[i]);
    }
}