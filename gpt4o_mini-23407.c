//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 100
#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 100

// Function to sanitize a string by removing unwanted characters
void sanitizeString(char* input, char* output) {
    int j = 0;
    for (int i = 0; input[i] != '\0' && i < MAX_INPUT_LENGTH; i++) {
        if (isalpha(input[i]) || isspace(input[i])) {
            output[j++] = input[i];
        }
    }
    output[j] = '\0'; // Null-terminate the sanitized string
}

// Function to validate email format
int isValidEmail(const char* email) {
    const char* atSymbol = strchr(email, '@');
    const char* dot = strrchr(email, '.');
    
    // Basic validation
    if (atSymbol == NULL || dot == NULL || atSymbol > dot) {
        return 0;
    }
    return 1;
}

// Function to sanitize the email input
void sanitizeEmail(const char* input, char* output) {
    int index = 0;
    for (int i = 0; input[i] != '\0' && i < MAX_EMAIL_LENGTH; i++) {
        if (isalnum(input[i]) || input[i] == '@' || input[i] == '.' || input[i] == '-') {
            output[index++] = input[i];
        }
    }
    output[index] = '\0'; // Null-terminate the sanitized string
}

int main() {
    char nameInput[MAX_INPUT_LENGTH];
    char emailInput[MAX_INPUT_LENGTH];
    char sanitizedName[MAX_NAME_LENGTH];
    char sanitizedEmail[MAX_EMAIL_LENGTH];

    printf("Welcome to the User Input Sanitizer!\n");

    // Input Name 
    printf("Please enter your name: ");
    fgets(nameInput, sizeof(nameInput), stdin);
    // Remove newline character if it's read by fgets
    nameInput[strcspn(nameInput, "\n")] = 0;

    // Sanitize Name
    sanitizeString(nameInput, sanitizedName);
    printf("Sanitized Name: %s\n", sanitizedName);

    // Input Email
    printf("Please enter your email: ");
    fgets(emailInput, sizeof(emailInput), stdin);
    // Remove newline character if it's read by fgets
    emailInput[strcspn(emailInput, "\n")] = 0;

    // Sanitize Email
    sanitizeEmail(emailInput, sanitizedEmail);
    
    // Validate Email
    if (isValidEmail(sanitizedEmail)) {
        printf("Sanitized Email: %s (Valid)\n", sanitizedEmail);
    } else {
        printf("Sanitized Email: %s (Invalid)\n", sanitizedEmail);
        printf("Please enter a valid email that contains '@' and '.'.\n");
    }

    return 0;
}