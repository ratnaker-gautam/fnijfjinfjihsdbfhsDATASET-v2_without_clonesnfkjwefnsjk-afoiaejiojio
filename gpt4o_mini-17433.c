//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function prototypes
void sanitize_input(char *input);
int is_valid_char(char c);
void get_input(char *buffer, size_t size);
void display_menu();
void process_choice(int choice);

#define BUFFER_SIZE 256

int main() {
    int choice;
    char input[BUFFER_SIZE];

    while (1) {
        display_menu();
        printf("Enter your choice (1-3, 0 to exit): ");
        get_input(input, sizeof(input));
        sanitize_input(input);
        
        choice = atoi(input);
        
        if (choice == 0) {
            printf("Exiting program. Goodbye!\n");
            break;
        }

        process_choice(choice);
    }

    return 0;
}

void display_menu() {
    printf("\n----- User Input Sanitizer -----\n");
    printf("1. Process input\n");
    printf("2. Change settings\n");
    printf("3. View help\n");
    printf("0. Exit\n");
}

void process_choice(int choice) {
    char input[BUFFER_SIZE];

    switch (choice) {
        case 1:
            printf("You selected 'Process input'. Please enter your text: ");
            get_input(input, sizeof(input));
            sanitize_input(input);
            printf("Processed input: %s\n", input);
            break;
        case 2:
            printf("You selected 'Change settings'. Settings are currently not configurable in this version.\n");
            break;
        case 3:
            printf("You selected 'View help'. This is a simple input sanitizer to ensure safe text processing.\n");
            break;
        default:
            printf("Invalid choice! Please select between 0 to 3.\n");
    }
}

void sanitize_input(char *input) {
    char sanitized[BUFFER_SIZE];
    int j = 0;

    for (int i = 0; input[i] != '\0' && i < BUFFER_SIZE; i++) {
        if (is_valid_char(input[i])) {
            sanitized[j++] = input[i];
        }
    }
    sanitized[j] = '\0';  // Null-terminate the sanitized string
    
    strcpy(input, sanitized); // Copy sanitized input back to original
}

int is_valid_char(char c) {
    // Allow only printable ASCII characters (32-126) excluding control characters
    return (c >= 32 && c <= 126);
}

void get_input(char *buffer, size_t size) {
    if (fgets(buffer, size, stdin) != NULL) {
        // Remove trailing newline character
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        }
    }
}