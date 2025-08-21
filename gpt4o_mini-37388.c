//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void printBinary(int n) {
    for (int i = sizeof(n) * 8 - 1; i >= 0; --i) {
        putchar((n & (1 << i)) ? '1' : '0');
    }
}

void convertToHex(int num) {
    char hex[20]; // Enough space for hexadecimal representation
    int index = 0; 
    while (num > 0) {
        int rem = num % 16;
        if (rem < 10) {
            hex[index++] = rem + '0'; 
        } else {
            hex[index++] = rem - 10 + 'A'; 
        }
        num /= 16; 
    }
    hex[index] = '\0'; 
    strrev(hex);
    printf("Hexadecimal: %s\n", hex);
}

void convertToOctal(int num) {
    char octal[20]; // Enough space for octal representation
    int index = 0;
    while (num > 0) {
        octal[index++] = (num % 8) + '0'; 
        num /= 8; 
    }
    octal[index] = '\0'; 
    strrev(octal);
    printf("Octal: %s\n", octal);
}

void strrev(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

void displayMenu() {
    printf("********** Hexadecimal Converter **********\n");
    printf("1. Convert Decimal to Hexadecimal\n");
    printf("2. Convert Decimal to Octal\n");
    printf("3. Convert Decimal to Binary\n");
    printf("4. Exit\n");
    printf("******************************************\n");
}

int main() {
    int choice;
    int number;

    do {
        displayMenu();
        printf("Enter your choice (1-4): ");
        if (scanf("%d", &choice) != 1) {
            fprintf(stderr, "Invalid input. Please enter a number from 1 to 4.\n");
            while(getchar() != '\n'); // clear the buffer
            continue;
        }

        switch (choice) {
            case 1:
                printf("Enter a decimal number: ");
                if (scanf("%d", &number) != 1) {
                    fprintf(stderr, "Invalid input for number.\n");
                    while(getchar() != '\n'); // clear the buffer
                    continue;
                }
                convertToHex(number);
                break;
            case 2:
                printf("Enter a decimal number: ");
                if (scanf("%d", &number) != 1) {
                    fprintf(stderr, "Invalid input for number.\n");
                    while(getchar() != '\n'); // clear the buffer
                    continue;
                }
                convertToOctal(number);
                break;
            case 3:
                printf("Enter a decimal number: ");
                if (scanf("%d", &number) != 1) {
                    fprintf(stderr, "Invalid input for number.\n");
                    while(getchar() != '\n'); // clear the buffer
                    continue;
                }
                printf("Binary: ");
                printBinary(number);
                putchar('\n');
                break;
            case 4:
                printf("Exiting the program. Goodbye!\n");
                exit(0);
                break;
            default:
                printf("Invalid choice. Please select a valid option (1-4).\n");
        }
    } while (choice != 4); // Repeat until the user chooses to exit

    return 0;
}