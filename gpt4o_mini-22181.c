//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function prototypes
void sanitize_input(char *input, size_t size);
int is_valid_character(char c);
void display_menu();
void perform_action(int choice);

#define MAX_INPUT_SIZE 100

int main() {
    char user_input[MAX_INPUT_SIZE];
    int user_choice;

    while (1) {
        // Display menu options
        display_menu();

        // Get user choice
        printf("Enter your choice (1-5, 0 to exit): ");
        fgets(user_input, sizeof(user_input), stdin);
        sanitize_input(user_input, sizeof(user_input));
        user_choice = atoi(user_input);

        if (user_choice == 0) {
            printf("Exiting the program. Goodbye!\n");
            break;
        }

        if (user_choice < 1 || user_choice > 5) {
            printf("Invalid choice. Please select a valid option.\n");
            continue;
        }

        // Perform action based on user choice
        perform_action(user_choice);
    }

    return 0;
}

// Sanitize the user input by removing any invalid characters
void sanitize_input(char *input, size_t size) {
    char sanitized[MAX_INPUT_SIZE];
    size_t j = 0;

    for (size_t i = 0; i < strlen(input); i++) {
        if (is_valid_character(input[i])) {
            sanitized[j++] = input[i];
        }
    }
    sanitized[j] = '\0';

    // Copy sanitized input back to the original variable
    strncpy(input, sanitized, size - 1);
    input[size - 1] = '\0';  // Ensure null termination
}

// Check if a character is valid
int is_valid_character(char c) {
    return isdigit(c) || c == '\n'; // Accept digits and newline
}

// Display the menu to the user
void display_menu() {
    printf("\n==== User Input Menu ====\n");
    printf("1. Print 'Hello World'\n");
    printf("2. Print 'C Programming is fun!'\n");
    printf("3. Print a random number\n");
    printf("4. Calculate factorial of a number\n");
    printf("5. Print current date and time\n");
    printf("===========================\n");
}

// Perform an action based on the user's choice
void perform_action(int choice) {
    int number;

    switch (choice) {
        case 1:
            printf("Hello World\n");
            break;
        case 2:
            printf("C Programming is fun!\n");
            break;
        case 3:
            printf("Random number: %d\n", rand() % 100);
            break;
        case 4:
            printf("Enter a positive integer: ");
            char input[MAX_INPUT_SIZE];
            fgets(input, sizeof(input), stdin);
            sanitize_input(input, sizeof(input));
            number = atoi(input);
            if (number < 0) {
                printf("Please enter a non-negative integer.\n");
            } else {
                unsigned long long factorial = 1;
                for (int i = 1; i <= number; i++) {
                    factorial *= i;
                }
                printf("Factorial of %d is %llu\n", number, factorial);
            }
            break;
        case 5:
            {
                time_t t;
                time(&t);
                printf("Current date and time: %s", ctime(&t));
            }
            break;
        default:
            printf("Invalid option chosen.\n");
            break;
    }
}