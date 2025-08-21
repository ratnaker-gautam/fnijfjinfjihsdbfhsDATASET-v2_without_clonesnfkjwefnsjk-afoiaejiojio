//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DIGITS 32
#define MAX_BINARY_DIGITS 8

// Function to convert decimal to binary
void decimal_to_binary(int decimal, char* binary) {
    int i = 0;
    int remainder = 0;
    while (decimal > 0) {
        remainder = decimal % 2;
        binary[i] = remainder + 48; // Convert remainder to ASCII
        decimal /= 2;
        i++;
    }
    binary[i] = '\0'; // Add null terminator
    reverse(binary); // Reverse the binary string
}

// Function to reverse a string
void reverse(char* str) {
    int i = 0;
    int j = strlen(str) - 1;
    while (i < j) {
        char temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
    }
}

// Function to convert binary to decimal
int binary_to_decimal(char* binary) {
    int decimal = 0;
    int power = 0;
    int i = 0;
    while (binary[i]!= '\0') {
        decimal += (binary[i] - 48) * pow(2, power); // Convert ASCII to integer and multiply by 2^power
        power++;
        i++;
    }
    return decimal;
}

int main() {
    char input[MAX_DIGITS];
    char binary[MAX_BINARY_DIGITS];
    int decimal;
    int choice;

    do {
        printf("Cyberpunk Binary Converter\n");
        printf("1. Decimal to Binary\n");
        printf("2. Binary to Decimal\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter a decimal number: ");
            scanf("%s", input);
            decimal_to_binary(atoi(input), binary);
            printf("Binary: %s\n", binary);
            break;
        case 2:
            printf("Enter a binary number: ");
            scanf("%s", input);
            decimal = binary_to_decimal(input);
            printf("Decimal: %d\n", decimal);
            break;
        case 3:
            printf("Exiting...\n");
            break;
        default:
            printf("Invalid choice!\n");
        }
    } while (choice!= 3);

    return 0;
}