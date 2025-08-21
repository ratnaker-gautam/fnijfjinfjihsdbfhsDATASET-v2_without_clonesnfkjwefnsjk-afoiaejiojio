//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256

void sanitize_input(char *input) {
    char *ptr = input;

    while (*ptr) {
        if (!isalnum(*ptr) && !isspace(*ptr)) {
            *ptr = '\0';  // truncate string at invalid character
            break;
        }
        ptr++;
    }
}

void get_input(char *prompt, char *input_buffer) {
    printf("%s", prompt);
    
    if (fgets(input_buffer, MAX_INPUT_SIZE, stdin) != NULL) {
        // Remove the newline character if present
        size_t len = strlen(input_buffer);
        if (len > 0 && input_buffer[len - 1] == '\n') {
            input_buffer[len - 1] = '\0';
        }
    } else {
        fprintf(stderr, "Error reading input!\n");
        exit(EXIT_FAILURE);
    }
    
    // Sanitize input
    sanitize_input(input_buffer);
}

int main() {
    char name[MAX_INPUT_SIZE];
    char email[MAX_INPUT_SIZE];

    // Surprising input from the user
    get_input("🎉 Welcome! What's your name? (Letters and numbers only) 🎉\n> ", name);
    printf("Nice to meet you, %s!\n", name);

    // Proceed to email input
    get_input("📧 Now, please provide your email address: (Restricted to letters, numbers, and symbols!) 📧\n> ", email);
    
    // Sanitize email
    sanitize_input(email);
    
    // Only allow basic validation for demonstration (actual emails would require more complex parsing)
    if (strstr(email, "@") == NULL || strstr(email, ".") == NULL) {
        printf("😲 Whoops! Your email seems odd. We've sanitized: %s\n", email);
    } else {
        printf("🎈 Thank you! You've entered a weird email: %s.\n", email);
    }

    // Comical safety notice
    printf("⚠️ Remember, always keep your data private! (Even from the unpredictable internet!) ⚠️\n");
    
    // Asking for age
    char age_input[MAX_INPUT_SIZE];
    get_input("🥳 All right, let's get your age! (Please enter numbers only!) 🥳\n> ", age_input);
    
    // Verify age
    int age = atoi(age_input);
    if (age <= 0) {
        printf("😱 Uh-oh! That doesn't look like a valid age!\n");
    } else {
        printf("🎂 Wow! You're %d years young! 🎂\n", age);
    }
    
    // Close with humor
    printf("✨ Thank you for playing the input sanitizer game! Remember, the more we sanitize, the safer we are! ✨\n");
    
    // End program
    return 0;
}