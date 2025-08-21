//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256

void welcome_message() {
    printf("🎉 Welcome to the Jolly Input Sanitizer! 🎉\n");
    printf("We are here to help you clean up your input!\n");
    printf("Let’s get started! 😊\n");
}

void sanitize_input(const char *input, char *sanitized) {
    int j = 0;
    int length = strlen(input);
    
    for (int i = 0; i < length; i++) {
        if (isalpha(input[i]) || isspace(input[i])) {
            sanitized[j++] = input[i]; // Keep letters and spaces
        }
    }
    sanitized[j] = '\0'; // Null-terminate the sanitized string
}

void display_result(const char *original, const char *sanitized) {
    printf("\n🎈 Original Input: \"%s\"\n", original);
    printf("✨ Sanitized Input: \"%s\"\n", sanitized);
    printf("Thank you for using our sanitizer! Have a fantastic day! 🌟\n");
}

int main() {
    char input[MAX_INPUT_LENGTH];
    char sanitized[MAX_INPUT_LENGTH];

    welcome_message();

    printf("Please enter your text: ");
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character if present
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    sanitize_input(input, sanitized);
    
    display_result(input, sanitized);
    
    return 0;
}