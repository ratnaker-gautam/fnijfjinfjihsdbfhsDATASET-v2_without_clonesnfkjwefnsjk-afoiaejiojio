//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256
#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 100
#define MAX_PHONE_LENGTH 15

// Function to sanitize name input
void sanitize_name(char *input, char *output) {
    int i = 0, j = 0;
    while (input[i] != '\0' && j < MAX_NAME_LENGTH - 1) {
        if (isalpha(input[i]) || isspace(input[i])) {
            output[j++] = input[i];
        }
        i++;
    }
    output[j] = '\0';
}

// Function to sanitize email input
void sanitize_email(char *input, char *output) {
    int i = 0, j = 0;
    while (input[i] != '\0' && j < MAX_EMAIL_LENGTH - 1) {
        if (isalnum(input[i]) || input[i] == '@' || input[i] == '.' || input[i] == '_') {
            output[j++] = input[i];
        }
        i++;
    }
    output[j] = '\0';
}

// Function to sanitize phone number input
void sanitize_phone(char *input, char *output) {
    int i = 0, j = 0;
    while (input[i] != '\0' && j < MAX_PHONE_LENGTH - 1) {
        if (isdigit(input[i]) || input[i] == '+' || input[i] == '-') {
            output[j++] = input[i];
        }
        i++;
    }
    output[j] = '\0';
}

// Main program
int main() {
    char name_input[MAX_INPUT_LENGTH];
    char email_input[MAX_INPUT_LENGTH];
    char phone_input[MAX_INPUT_LENGTH];

    char sanitized_name[MAX_NAME_LENGTH];
    char sanitized_email[MAX_EMAIL_LENGTH];
    char sanitized_phone[MAX_PHONE_LENGTH];

    // Input name
    printf("Enter your name: ");
    fgets(name_input, sizeof(name_input), stdin);
    sanitize_name(name_input, sanitized_name);
    printf("Sanitized Name: %s\n", sanitized_name);

    // Input email
    printf("Enter your email: ");
    fgets(email_input, sizeof(email_input), stdin);
    sanitize_email(email_input, sanitized_email);
    printf("Sanitized Email: %s\n", sanitized_email);

    // Input phone number
    printf("Enter your phone number: ");
    fgets(phone_input, sizeof(phone_input), stdin);
    sanitize_phone(phone_input, sanitized_phone);
    printf("Sanitized Phone Number: %s\n", sanitized_phone);

    // Validation
    if (strlen(sanitized_name) == 0) {
        printf("Invalid name entered.\n");
    } else if (strlen(sanitized_email) == 0 || !strstr(sanitized_email, "@")) {
        printf("Invalid email entered.\n");
    } else if (strlen(sanitized_phone) < 10) {
        printf("Invalid phone number entered.\n");
    } else {
        printf("All inputs sanitized successfully.\n");
    }

    return 0;
}