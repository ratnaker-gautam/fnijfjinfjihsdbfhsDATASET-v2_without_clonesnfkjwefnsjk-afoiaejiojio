//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function prototypes
void printHex(int num);
int isValidInput(char *input);

int main() {
    char input[50];
    int num;

    printf("Welcome to the Decimal to Hexadecimal Converter!\n");
    printf("Please enter a positive integer (or type 'exit' to quit): \n");

    while (1) {
        printf("> ");
        fgets(input, sizeof(input), stdin);

        // Remove the newline character at the end
        input[strcspn(input, "\n")] = 0;

        // Check if the user wants to exit
        if (strcmp(input, "exit") == 0) {
            printf("Thank you for using the converter! Goodbye!\n");
            break;
        }

        // Validate the input
        if (!isValidInput(input)) {
            printf("Invalid input! Please enter a positive integer.\n");
            continue;
        }

        // Convert the input to an integer
        num = atoi(input);

        // Call the function to print the hexadecimal equivalent
        printf("The hexadecimal value of %d is: ", num);
        printHex(num);
        printf("\n");
    }

    return 0;
}

// Function to print the hexadecimal representation
void printHex(int num) {
    // Create a character array for hexadecimal values
    char hexDigits[] = "0123456789ABCDEF";
    char hex[20]; // Assuming maximum size for hex representation
    int index = 0;

    // Handle the case where num is 0
    if (num == 0) {
        printf("0");
        return;
    }

    // Convert the number to hexadecimal
    while (num > 0) {
        int remainder = num % 16; // Get the remainder
        hex[index++] = hexDigits[remainder]; // Store corresponding hex digit
        num /= 16; // Divide by 16 to move to the next digit
    }

    // Print hexadecimal in reverse order
    for (int i = index - 1; i >= 0; i--) {
        printf("%c", hex[i]);
    }
}

// Function to validate user input
int isValidInput(char *input) {
    // Check if the string is empty
    if (strlen(input) == 0) {
        return 0;
    }

    // Check if the string represents a positive integer
    for (int i = 0; i < strlen(input); i++) {
        if (input[i] < '0' || input[i] > '9') {
            return 0; // Invalid character found
        }
    }

    return 1; // Input is valid
}