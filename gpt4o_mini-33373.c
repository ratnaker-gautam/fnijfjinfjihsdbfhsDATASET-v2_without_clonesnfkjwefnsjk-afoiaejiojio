//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 20

void print_binary(unsigned int n) {
    if (n > 1) {
        print_binary(n >> 1);
    }
    printf("%d", n & 1);
}

void convert_to_hex(unsigned int num) {
    char hex[MAX_SIZE];
    int index = 0;

    // If num is zero, just print '0'
    if (num == 0) {
        printf("Hexadecimal: 0\n");
        return;
    }

    while (num != 0) {
        int temp = num % 16;

        if (temp < 10) {
            hex[index++] = temp + '0'; // convert to character
        } else {
            hex[index++] = temp - 10 + 'A'; // convert to character ('A'-'F')
        }
        num = num / 16;
    }

    printf("Hexadecimal: ");
    for (int i = index - 1; i >= 0; i--) {
        printf("%c", hex[i]); // print in reverse order
    }
    printf("\n");
}

void convert_to_octal(unsigned int num) {
    char octal[MAX_SIZE];
    int index = 0;

    // If num is zero, just print '0'
    if (num == 0) {
        printf("Octal: 0\n");
        return;
    }

    while (num != 0) {
        octal[index++] = (num % 8) + '0'; // convert to character
        num /= 8;
    }

    printf("Octal: ");
    for (int i = index - 1; i >= 0; i--) {
        printf("%c", octal[i]); // print in reverse order
    }
    printf("\n");
}

int main() {
    unsigned int number;
    char choice;

    printf("Welcome to the Number Base Converter!\n");
    printf("Convert a decimal number into its binary, octal, and hexadecimal equivalents.\n");

    while (1) {
        printf("\nEnter a positive integer (0 to exit): ");
        char input[MAX_SIZE];
        fgets(input, sizeof(input), stdin);
        
        // Convert input string to unsigned integer
        number = strtoul(input, NULL, 10);
        
        if (number == 0) { // Exit condition
            break;
        }

        printf("You entered: %u\n", number);
        
        printf("Binary representation: ");
        print_binary(number);
        printf("\n");

        convert_to_octal(number);
        convert_to_hex(number);

        // Ask if the user wants to convert another number
        printf("\nDo you want to convert another number? (y/n): ");
        choice = getchar();
        getchar(); // Consume the newline character left in the buffer
        if (choice != 'y' && choice != 'Y') {
            break;
        }
    }

    printf("Thank you for using the Number Base Converter. Goodbye!\n");
    return 0;
}