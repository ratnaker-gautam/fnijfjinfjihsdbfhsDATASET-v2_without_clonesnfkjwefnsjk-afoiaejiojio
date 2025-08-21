//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256

void sanitize_input(char *input, char *sanitized) {
    int j = 0;
    for (int i = 0; input[i] != '\0' && i < MAX_INPUT_SIZE; i++) {
        if (isalnum(input[i]) || isspace(input[i])) { // Allow alphanumeric characters and spaces
            sanitized[j++] = input[i];
        }
    }
    sanitized[j] = '\0'; // Null terminate the sanitized string
}

void whimsical_response(const char *sanitized) {
    printf("\n✨ You've entered a magical string! 🌟✨\n");
    printf("Here in Fantasia, we honor only the pure and clean:\n");
    printf("Your sanitized input is:\n");
    printf("\"%s\"\n", sanitized);
    printf("May your input spread joy and happiness! 🌈\n");
}

void greet_user() {
    printf("🌟 Welcome to the Great Input Sanitizer! 🎉\n");
    printf("Please enter your text (max %d characters):\n", MAX_INPUT_SIZE - 1);
}

int main() {
    char user_input[MAX_INPUT_SIZE];
    char sanitized_input[MAX_INPUT_SIZE];

    greet_user();

    // Read user input
    if (fgets(user_input, sizeof(user_input), stdin) != NULL) {
        // Remove newline character from fgets
        user_input[strcspn(user_input, "\n")] = 0;

        sanitize_input(user_input, sanitized_input);

        // Show whimsical response
        whimsical_response(sanitized_input);
    } else {
        printf("Oh no! I couldn't capture your enchanting input!\n");
    }

    printf("Thank you for visiting the realm of sanitized inputs. 🌎✨\n");
    return 0;
}