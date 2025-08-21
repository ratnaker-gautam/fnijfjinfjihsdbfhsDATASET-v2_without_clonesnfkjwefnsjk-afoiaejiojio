//GPT-4o-mini DATASET v1.0 Category: Binary Converter ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 128
#define BINARY_SIZE 9 // 8 bits + 1 for null terminator

// Function declarations
void convert_to_binary(int number, char* binary_representation);
int is_valid_input(const char* str);
void clear_input_buffer();
void paranoid_mode(char* message);

int main() {
    char input[MAX_INPUT_SIZE];
    char binary[BINARY_SIZE];
    int number;

    printf("Welcome to the Paranoid Binary Converter.\n");
    printf("I know you want to input a number. Be careful!\n");

    while (1) {
        printf("Please enter a decimal number (0 to exit): ");
        if (fgets(input, MAX_INPUT_SIZE, stdin) == NULL) {
            paranoid_mode("Input error detected!");
            continue;  
        }

        // Strip newline character
        input[strcspn(input, "\n")] = 0;

        // Check for exit condition
        if (strcmp(input, "0") == 0) {
            printf("Exiting the paranoid binary converter. Don't forget to lock your doors!\n");
            break;
        }

        // Validate input
        if (!is_valid_input(input)) {
            paranoid_mode("Invalid input detected! Please input only numbers.");
            clear_input_buffer();
            continue;  
        }

        // Convert input string to integer
        number = atoi(input);

        // Check if number is negative
        if (number < 0) {
            paranoid_mode("Negative numbers may lead to unexpected behavior!");
            clear_input_buffer();
            continue;
        }
        
        // Convert to binary representation
        convert_to_binary(number, binary);

        // Display the result
        printf("The binary representation of %d is: %s\n", number, binary);
    }

    return 0;
}

// Convert decimal to binary
void convert_to_binary(int number, char* binary_representation) {
    binary_representation[BINARY_SIZE - 1] = '\0'; // Null-terminate
    for (int i = BINARY_SIZE - 2; i >= 0; i--) {
        binary_representation[i] = (number % 2) ? '1' : '0';
        number /= 2;
    }
}

// Validate if the input string is a proper number
int is_valid_input(const char* str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] < '0' || str[i] > '9') {
            return 0; // Not a valid number
        }
    }
    return 1; // Valid number
}

// Clear input buffer function to flush unwanted inputs
void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF); // Clear until new line or EOF
}

// Display paranoid messages
void paranoid_mode(char* message) {
    printf("Warning! %s Please be more cautious next time...\n", message);
    printf("Check your surroundings before continuing...\n");
    // Simulating paranoid behavior
    printf("Is someone watching you? Always double-check...\n");
    printf("Press enter to continue...\n");
    while (getchar() != '\n'); // Wait for enter
}