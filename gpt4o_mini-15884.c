//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 1024
#define SANITIZED_SIZE MAX_INPUT_SIZE

// Function to sanitize user input
void sanitize_input(const char* input, char* sanitized) {
    int j = 0;
    for (int i = 0; input[i] != '\0' && j < SANITIZED_SIZE - 1; i++) {
        // Allow only alphanumeric characters and spaces
        if (isalnum(input[i]) || isspace(input[i])) {
            sanitized[j++] = input[i];
        }
    }
    sanitized[j] = '\0'; // Null-terminate the sanitized string
}

// Function to visualize the input as a bouncing ball animation
void bouncing_ball() {
    printf("\nBouncing Ball Animation: \n");

    for (int j = 0; j < 10; j++) {
        for (int i = 0; i < 10; i++) { // Simulating "fall"
            if (i == j) {
                printf("O");
            } else {
                printf(" ");
            }
            fflush(stdout);
        }
        printf("\n");
        usleep(200000); // Slow down the animation
    }
}

int main() {
    char input[MAX_INPUT_SIZE];
    char sanitized[SANITIZED_SIZE];

    printf("Welcome to the Input Sanitizer!\n");
    printf("Enter some text (letters, numbers, and spaces are allowed):\n");
    
    // Get user input
    fgets(input, MAX_INPUT_SIZE, stdin);
    
    // Sanitize the input
    sanitize_input(input, sanitized);

    printf("\nBefore Sanitization: %s", input);
    printf("After Sanitization: %s\n", sanitized);
    
    bouncing_ball(); // Let's make things a bit more fun!

    printf("Thank you for using the Input Sanitizer! Have a great day!\n");
    return 0;
}