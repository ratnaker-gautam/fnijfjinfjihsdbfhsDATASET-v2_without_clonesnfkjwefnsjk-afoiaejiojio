//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <regex.h>

#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100
#define MAX_SANITIZED_LENGTH 200

// Function to sanitize input for the name
void sanitize_name(const char *input, char *output) {
    int j = 0;
    for (int i = 0; input[i] && j < MAX_SANITIZED_LENGTH - 1; i++) {
        // Allow only alphabets and spaces
        if ((input[i] >= 'A' && input[i] <= 'Z') || 
            (input[i] >= 'a' && input[i] <= 'z') || 
            input[i] == ' ') {
            output[j++] = input[i];
        }
    }
    output[j] = '\0'; // Null-terminate the sanitized output
}

// Function to validate email format using regex
int validate_email(const char *email) {
    const char *email_regex = "^[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\\.[A-Z|a-z]{2,}$";
    regex_t regex;
    int result;

    // Compile regex
    result = regcomp(&regex, email_regex, REG_EXTENDED);
    if (result) {
        fprintf(stderr, "Could not compile regex\n");
        exit(1);
    }

    // Execute regex
    result = regexec(&regex, email, 0, NULL, 0);
    regfree(&regex); // Free regex memory

    return !result; // Returns 1 if valid, 0 if invalid
}

int main() {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char sanitized_name[MAX_SANITIZED_LENGTH];

    printf("Welcome to the Input Sanitizer Program!\n");

    // Get user's name
    printf("Please enter your name: ");
    fgets(name, sizeof(name), stdin);
    // Remove newline character from input
    name[strcspn(name, "\n")] = '\0';

    // Sanitize name input
    sanitize_name(name, sanitized_name);
    printf("Sanitized Name: %s\n", sanitized_name);

    // Get user's email
    while (1) {
        printf("Please enter your email: ");
        fgets(email, sizeof(email), stdin);
        // Remove newline character from input
        email[strcspn(email, "\n")] = '\0';

        // Validate email format
        if (validate_email(email)) {
            printf("Valid Email: %s\n", email);
            break; // exit loop if the email is valid
        } else {
            printf("Invalid email format. Please try again.\n");
        }
    }

    printf("Thank you for using the Input Sanitizer Program!\n");
    return 0;
}