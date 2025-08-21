//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT 100   // Maximum input size
#define BOUNDARY_LOW 1  // Minimum allowed input
#define BOUNDARY_HIGH 100 // Maximum allowed input
#define ERRSYMBOL '!'   // Symbol used to indicate invalid input

// Function declarations
char *sanitizeInput(char *input);
int isInteger(char *str);
int isWithinBounds(int number);
void printMenu();
void processInput();

int main() {
    printMenu();  // Display the menu
    processInput();  // Process the user input
    return 0;
}

// Function to sanitize the input string
char *sanitizeInput(char *input) {
    static char sanitized[MAX_INPUT];
    int index = 0;
    
    // Loop through the input string
    for (int i = 0; input[i] != '\0' && index < MAX_INPUT - 1; i++) {
        // Add only valid characters (digits)
        if (isdigit(input[i])) {
            sanitized[index++] = input[i];
        }
        // If an invalid character is found, stop processing
        else if (!isspace(input[i])) {
            printf("Invalid character detected: %c\n", input[i]);
            sanitized[0] = ERRSYMBOL; // Indicate invalid input
            sanitized[1] = '\0'; // Terminate the string
            return sanitized;
        }
    }
    sanitized[index] = '\0'; // Null-terminate the string
    return sanitized;
}

// Function to check if the input string can be converted to a valid integer
int isInteger(char *str) {
    if (str[0] == ERRSYMBOL) return 0; // Invalid input indicates non-integer
    for (int i = 0; str[i] != '\0'; i++) {
        if (!isdigit(str[i])) return 0;
    }
    return 1;
}

// Function to check if the number is within valid defined boundaries
int isWithinBounds(int number) {
    return (number >= BOUNDARY_LOW && number <= BOUNDARY_HIGH);
}

// Function to display the menu to the user
void printMenu() {
    printf("=====================================\n");
    printf("       Input Sanitization Menu       \n");
    printf("=====================================\n");
    printf("Please enter a whole number between %d and %d:\n", BOUNDARY_LOW, BOUNDARY_HIGH);
}

// Function to process user input
void processInput() {
    char input[MAX_INPUT];
    char *sanitizedInput;
    int number;

    // Read user input
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Sanitize the input
        sanitizedInput = sanitizeInput(input);

        // Check if sanitized input is a valid integer
        if (isInteger(sanitizedInput)) {
            number = atoi(sanitizedInput);

            // Check if the number is within the defined boundaries
            if (isWithinBounds(number)) {
                printf("Valid input received: %d\n", number);
            } else {
                printf("Input out of bounds! Please enter a number between %d and %d.\n", BOUNDARY_LOW, BOUNDARY_HIGH);
            }
        } else {
            printf("Invalid input detected. Please provide a valid whole number.\n");
        }
    }
}