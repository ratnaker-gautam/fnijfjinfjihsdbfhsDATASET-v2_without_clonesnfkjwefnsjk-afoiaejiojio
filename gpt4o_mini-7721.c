//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUFFER_SIZE 256

// Function to sanitize user input
void sanitize_input(char* input, size_t size) {
    for (size_t i = 0; i < size; i++) {
        // Convert to lowercase
        input[i] = tolower(input[i]);
        // Remove any unwanted characters
        if (!isalnum(input[i]) && input[i] != ' ' && input[i] != '.' && input[i] != '-') {
            input[i] = '\0';
            break;
        }
    }
}

// Function to check if input is safe to use further
int is_safe_input(const char* input) {
    // Check for forbidden phrases or commands
    const char* forbidden_words[] = {"drop", "table", "select", "insert", "delete", "from", "--", ";"};
    
    for (size_t i = 0; i < sizeof(forbidden_words) / sizeof(forbidden_words[0]); i++) {
        if (strstr(input, forbidden_words[i]) != NULL) {
            return 0; // Unsafe input
        }
    }
    return 1; // Safe input
}

void get_user_input(char* buffer, size_t size) {
    printf("Please enter your command or text (max %zu characters): ", size - 1);
    if (fgets(buffer, size, stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = 0; // Remove newline character
        sanitize_input(buffer, strlen(buffer));
    }
}

int main() {
    char user_input[BUFFER_SIZE];

    while (1) {
        get_user_input(user_input, BUFFER_SIZE);
        
        if (!is_safe_input(user_input)) {
            printf("Warning: Unsafe command entered! Please avoid SQL-like inputs.\n");
            continue;
        }

        printf("Your sanitized input is: \"%s\"\n", user_input);
        
        // You may want to implement further processing of `user_input` here

        // Option to stop the program
        if (strcmp(user_input, "exit") == 0) {
            printf("Exiting the program. Goodbye!\n");
            break;
        }
    }

    return 0;
}