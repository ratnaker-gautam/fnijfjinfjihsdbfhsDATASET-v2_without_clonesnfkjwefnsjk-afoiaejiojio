//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>

int is_valid_number(char *str);
void convert_to_hexadecimal(int num);

int main() {
    char input[20];
    int decimal_number;
    char choice;

    printf("Welcome to the Decimal to Hexadecimal Converter!\n");
    printf("Type 'exit' to quit at any time.\n");

    while (1) {
        printf("Enter a decimal number: ");
        fgets(input, sizeof(input), stdin);

        // Check if the user wants to exit
        if (strncmp(input, "exit", 4) == 0) {
            printf("Thank you for using the converter. Goodbye!\n");
            break;
        }

        // Validate user input
        if (is_valid_number(input)) {
            decimal_number = atoi(input);
            printf("The hexadecimal representation of %d is: ", decimal_number);
            convert_to_hexadecimal(decimal_number);
            printf("\n");
        } else {
            printf("Invalid input. Please enter a valid decimal number.\n");
        }

        printf("Would you like to convert another number? (y/n): ");
        choice = getchar();
        getchar(); // consume newline character
        if (choice != 'y' && choice != 'Y') {
            printf("Thank you for using the converter. Goodbye!\n");
            break;
        }
    }

    return 0;
}

int is_valid_number(char *str) {
    // Check if the string is a valid decimal number
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] < '0' || str[i] > '9') {
            // Handle negative signs
            if (i > 0 && str[i] == '-' && i == 0) continue;
            // Handle new line and whitespace characters
            if (str[i] == '\n' || str[i] == ' ') continue;
            return 0;
        }
    }
    return 1;
}

void convert_to_hexadecimal(int num) {
    if (num < 0) {
        printf("-");
        num = -num;
    }

    char hex_digits[] = "0123456789ABCDEF";
    char hex_result[20];
    int index = 0;

    do {
        hex_result[index++] = hex_digits[num % 16];
        num /= 16;
    } while (num > 0);
    
    // Print the hex result in reverse order
    for (int i = index - 1; i >= 0; i--) {
        putchar(hex_result[i]);
    }
}