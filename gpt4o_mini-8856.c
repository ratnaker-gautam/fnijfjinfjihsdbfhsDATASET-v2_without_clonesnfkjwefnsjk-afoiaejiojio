//GPT-4o-mini DATASET v1.0 Category: Binary Converter ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 32

// Function to convert an integer to a binary string
void int_to_binary(int num, char *binary) {
    int i;
    for (i = MAX_SIZE - 1; i >= 0; i--) {
        binary[i] = (num % 2) ? '1' : '0';
        num /= 2;
    }
    binary[MAX_SIZE] = '\0'; // Null-terminate the string
}

// Function to print the binary representation
void print_binary(const char *binary) {
    printf("Binary representation: ");
    int leading_zero = 1;
    for (int i = 0; i < MAX_SIZE; i++) {
        // Skip leading zeros
        if (leading_zero && binary[i] == '0') {
            continue;
        }
        leading_zero = 0;
        putchar(binary[i]);
    }
    // If the number was zero
    if (leading_zero) {
        putchar('0');
    }
    putchar('\n');
}

// Function to validate the user input
int validate_input(const char *input) {
    for (int i = 0; input[i] != '\0'; i++) {
        if (input[i] < '0' || input[i] > '9') {
            return 0; // Invalid input containing non-digit character
        }
    }
    return 1; // Valid input
}

int main() {
    char input[100];
    char binary[MAX_SIZE + 1];

    printf("Welcome to the Integer to Binary Converter!\n");
    printf("Please enter a non-negative integer: ");

    // Loop until valid input is received
    while (1) {
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0'; // Remove the newline character

        if (!validate_input(input)) {
            printf("Invalid input. Please enter a non-negative integer: ");
            continue;
        }

        int num = atoi(input);
        if (num < 0) {
            printf("Please enter a non-negative integer: ");
            continue;
        }

        int_to_binary(num, binary);
        print_binary(binary);
        break; // exit the loop
    }

    // Additional functionality: Convert binary back to integer
    printf("Would you like to convert binary back to integer? (y/n): ");
    char choice;
    scanf(" %c", &choice);
    
    if (choice == 'y' || choice == 'Y') {
        printf("Enter a binary number (up to 32 bits): ");
        char bin_input[MAX_SIZE + 1];
        scanf("%s", bin_input);
        
        // Validate the binary input
        int is_valid_binary = 1;
        for (int i = 0; bin_input[i] != '\0'; i++) {
            if (bin_input[i] != '0' && bin_input[i] != '1') {
                is_valid_binary = 0;
                break;
            }
        }

        if (!is_valid_binary) {
            printf("Invalid binary input.\n");
        } else {
            int converted_num = 0;
            for (int i = 0; i < strlen(bin_input); i++) {
                converted_num = (converted_num << 1) | (bin_input[i] - '0');
            }
            printf("The decimal value is: %d\n", converted_num);
        }
    } else {
        printf("Thank you for using the converter!\n");
    }

    return 0;
}