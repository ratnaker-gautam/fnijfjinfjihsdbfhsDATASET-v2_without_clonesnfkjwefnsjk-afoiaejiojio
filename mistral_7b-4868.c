//MISTRAL-7B DATASET v1.0 Category: Spam Detection System ; Style: calm
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_EMAIL_SIZE 256
#define NUM_KEYWORDS 10

// Define keywords that are commonly found in spam emails
const char* keywords[NUM_KEYWORDS] = {
    "viagra",
    "cialis",
    "levitra",
    "free",
    "money",
    "win",
    "prize",
    "lottery",
    "offer",
    "discount"
};

// Function to check if a given string is all alphabets
bool isAlpha(const char* str) {
    for (size_t i = 0; str[i] != '\0'; i++) {
        if (!isalpha(str[i])) {
            return false;
        }
    }
    return true;
}

// Function to check if an email is valid (RFC 5322)
bool isValidEmail(const char* email) {
    size_t labelLen;
    int atSignPos = -1, dotPos = -1;

    // Check for proper email format
    for (size_t i = 0; email[i] != '\0'; i++) {
        if (email[i] == '@') {
            atSignPos = i;
            labelLen = i + 1;
            break;
        }
        if (email[i] == '.') {
            dotPos = i;
        }
    }

    // Check for valid label length
    if (atSignPos < 0 || dotPos < atSignPos || labelLen < 1 || labelLen > MAX_EMAIL_SIZE - dotPos) {
        return false;
    }

    // Check if the label contains only alphabets, numbers and hyphens
    for (size_t j = 0; j < labelLen; j++) {
        if (!isalpha(email[atSignPos + j]) && email[atSignPos + j] != '.' && email[atSignPos + j] != '-') {
            return false;
        }
    }

    return true;
}

// Function to check if an email contains any spam keywords
bool containsSpamKeyword(const char* email) {
    for (size_t i = 0; i < NUM_KEYWORDS; i++) {
        size_t keywordLen = strlen(keywords[i]);
        for (size_t j = 0; j < strlen(email) - keywordLen + 1; j++) {
            if (strncmp(email + j, keywords[i], keywordLen) == 0) {
                return true;
            }
        }
    }

    return false;
}

int main() {
    char email[MAX_EMAIL_SIZE];

    printf("Enter your email: ");
    fgets(email, MAX_EMAIL_SIZE, stdin);
    email[strcspn(email, "\n")] = '\0';

    // Check if email is valid and not empty
    if (!isValidEmail(email) || strlen(email) == 0) {
        printf("Invalid email.\n");
        return 1;
    }

    // Check if email contains any spam keywords
    if (containsSpamKeyword(email)) {
        printf("This email contains spam keywords and may be a spam email.\n");
    } else {
        printf("This email is safe.\n");
    }

    return 0;
}