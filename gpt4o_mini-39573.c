//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LEN 50
#define MAX_EMAIL_LEN 100
#define MAX_PHONE_LEN 15

// Function to sanitize name input
void sanitizeName(char *name) {
    char sanitized[MAX_NAME_LEN];
    int j = 0;

    for (int i = 0; name[i] != '\0' && i < MAX_NAME_LEN; i++) {
        if (isalpha(name[i]) || isspace(name[i])) {
            sanitized[j++] = name[i];
        }
    }
    sanitized[j] = '\0';
    strcpy(name, sanitized);
}

// Function to sanitize email input
void sanitizeEmail(char *email) {
    char sanitized[MAX_EMAIL_LEN];
    int j = 0;

    for (int i = 0; email[i] != '\0' && i < MAX_EMAIL_LEN; i++) {
        if (isalnum(email[i]) || email[i] == '@' || email[i] == '.' || email[i] == '-') {
            sanitized[j++] = email[i];
        }
    }
    sanitized[j] = '\0';
    strcpy(email, sanitized);
}

// Function to sanitize phone number input
void sanitizePhone(char *phone) {
    char sanitized[MAX_PHONE_LEN];
    int j = 0;

    for (int i = 0; phone[i] != '\0' && i < MAX_PHONE_LEN; i++) {
        if (isdigit(phone[i]) || phone[i] == '-') {
            sanitized[j++] = phone[i];
        }
    }
    sanitized[j] = '\0';
    strcpy(phone, sanitized);
}

// Function to display a cheerful message
void displayMessage(const char *name, const char *email, const char *phone) {
    printf("\n🎉 Hooray! You have successfully entered your information! 🎉\n");
    printf("Hello %s!\n", name);
    printf("Your sanitized email is: %s\n", email);
    printf("Your sanitized phone number is: %s\n", phone);
    printf("Thank you for sharing! Have a great day! ☀️\n");
}

int main() {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
    char phone[MAX_PHONE_LEN];

    // User input
    printf("🌟 Welcome to the Happy Input Sanitizer! 🌟\n");
    printf("Please enter your name: ");
    fgets(name, MAX_NAME_LEN, stdin);
    name[strcspn(name, "\n")] = '\0';  // Remove the newline character

    printf("Please enter your email: ");
    fgets(email, MAX_EMAIL_LEN, stdin);
    email[strcspn(email, "\n")] = '\0'; // Remove the newline character

    printf("Please enter your phone number: ");
    fgets(phone, MAX_PHONE_LEN, stdin);
    phone[strcspn(phone, "\n")] = '\0'; // Remove the newline character

    // Sanitizing inputs
    sanitizeName(name);
    sanitizeEmail(email);
    sanitizePhone(phone);

    // Displaying the cheerful message
    displayMessage(name, email, phone);

    return 0;
}