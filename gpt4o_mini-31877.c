//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>

// Function to validate if the input is a valid integer
int is_valid_integer(char *input) {
    char *ptr;
    long val = strtol(input, &ptr, 10);
    // Check for empty input or if the entire string was converted
    if (*ptr != '\0' || ptr == input || val < 0) {
        return 0; // Not a valid integer
    }
    return 1; // Valid integer
}

// Function to convert decimal to hexadecimal
void decimal_to_hexadecimal(int decimal, char *hexadecimal) {
    sprintf(hexadecimal, "%X", decimal);
}

// Function to display the hexadecimal result
void display_result(int decimal, char *hexadecimal) {
    printf("Decimal: %d\n", decimal);
    printf("Hexadecimal: %s\n", hexadecimal);
}

int main() {
    char input[100];
    int decimal;
    char hexadecimal[20];

    printf("Welcome to the Decimal to Hexadecimal Converter!\n");

    while (1) {
        printf("Please enter a non-negative decimal integer (or type 'exit' to quit): ");
        fgets(input, sizeof(input), stdin);

        // Remove newline char, if present
        input[strcspn(input, "\n")] = 0;

        // Check for exit condition
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the program. Goodbye!\n");
            break;
        }

        // Validate the input
        if (!is_valid_integer(input)) {
            printf("Invalid input! Please enter a valid non-negative integer.\n");
            continue;
        }

        // Convert the valid input to integer
        decimal = atoi(input);

        // Convert decimal to hexadecimal
        decimal_to_hexadecimal(decimal, hexadecimal);

        // Display the result
        display_result(decimal, hexadecimal);
    }

    return 0;
}