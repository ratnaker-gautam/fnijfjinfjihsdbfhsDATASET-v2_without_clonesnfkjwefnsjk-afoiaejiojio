//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUFFER_SIZE 256

// Function to sanitize input by removing non-alphanumeric characters
void sanitize_input(char *input) {
    char sanitized[BUFFER_SIZE];
    int j = 0;

    for (int i = 0; input[i] != '\0'; i++) {
        if (isalnum((unsigned char)input[i])) {
            sanitized[j++] = input[i];
        }
    }
    sanitized[j] = '\0';
    strcpy(input, sanitized);
}

// Function to read user input with sanitization
void read_user_input() {
    char input[BUFFER_SIZE];

    printf("Greetings, brave user! \n");
    printf("Please enter your input (only alphanumeric characters allowed): \n");

    // Read input from user
    fgets(input, BUFFER_SIZE, stdin);

    // Remove newline character if exists
    input[strcspn(input, "\n")] = 0;

    // Sanitize the input
    sanitize_input(input);

    printf("Sanitized Input: \"%s\"\n", input);
}

// Custom function to calculate the length of the input
int calculate_length(const char *input) {
    int count = 0;
    while (input[count] != '\0') {
        count++;
    }
    return count;
}

// Main function
int main() {
    char choice[BUFFER_SIZE];

    do {
        read_user_input();

        printf("Would you like to enter another input? (yes/no): ");
        fgets(choice, BUFFER_SIZE, stdin);
        
        // Remove newline character if exists
        choice[strcspn(choice, "\n")] = 0;
        
        sanitize_input(choice);

    } while (strcmp(choice, "yes") == 0);

    printf("Thank you for using the Input Sanitizer! \n");
    return 0;
}