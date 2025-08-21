//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

void to_hexadecimal(int decimal, char* hex_buffer) {
    int remainder, i = 0;
    do {
        remainder = decimal % 16;
        if (remainder < 10)
            hex_buffer[i++] = remainder + '0';
        else
            hex_buffer[i++] = remainder - 10 + 'A';
        decimal /= 16;
    } while (decimal > 0);
    hex_buffer[i] = '\0';

    // Reverse the string
    for (int j = 0; j < i / 2; j++) {
        char temp = hex_buffer[j];
        hex_buffer[j] = hex_buffer[i - j - 1];
        hex_buffer[i - j - 1] = temp;
    }
}

void convert_and_display(int number) {
    char hex_buffer[100];
    to_hexadecimal(number, hex_buffer);
    printf("Decimal: %d -> Hexadecimal: %s\n", number, hex_buffer);
}

int is_valid_integer(const char *input) {
    for (int i = 0; input[i] != '\0'; i++) {
        if (!isdigit(input[i])) {
            return 0; // Not valid
        }
    }
    return 1; // Valid
}

int main() {
    char input[100];
    int decimal_number;

    printf("Welcome to the Decimal to Hexadecimal Converter!\n");
    printf("Please enter a non-negative integer (or type 'exit' to quit): \n");

    while (1) {
        printf("Input: ");
        fgets(input, sizeof(input), stdin);

        // Remove newline character if it exists
        input[strcspn(input, "\n")] = 0;

        // Check if user wants to exit
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the program. Goodbye!\n");
            break;
        }

        // Validate input
        if (is_valid_integer(input)) {
            decimal_number = atoi(input);
            if (decimal_number < 0) {
                printf("Please enter a non-negative integer.\n");
            } else {
                convert_and_display(decimal_number);
            }
        } else {
            printf("Invalid input. Please enter a non-negative integer.\n");
        }
    }

    return 0;
}