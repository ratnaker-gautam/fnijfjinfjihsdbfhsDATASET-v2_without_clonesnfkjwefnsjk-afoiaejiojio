//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 1000000 // Maximum size of input string

// Function to convert binary to decimal
int binaryToDecimal(char* binary) {
    int decimal = 0, i = 0;
    while (binary[i]) {
        if (binary[i] == '1') {
            decimal += pow(2, strlen(binary) - i - 1);
        }
        i++;
    }
    return decimal;
}

// Function to convert decimal to binary
void decimalToBinary(int decimal, char* binary) {
    int i = 0;
    while (decimal > 0) {
        binary[i++] = (decimal % 2) + '0';
        decimal /= 2;
    }
    binary[i] = '\0';
    reverse(binary);
}

// Function to reverse a string
void reverse(char* str) {
    int i, j;
    char temp;
    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

int main() {
    char input[MAX_SIZE];
    char binary[MAX_SIZE];
    int decimal;
    int choice;
    do {
        printf("Enter a decimal number (up to %d digits): ", MAX_SIZE - 1);
        fgets(input, MAX_SIZE, stdin);
        input[strcspn(input, "\n")] = '\0'; // Remove newline character
        if (strlen(input) > MAX_SIZE - 1) {
            printf("Input too long. Please enter a smaller number.\n");
        } else if (isdigit(input[0]) == 0) {
            printf("Input must be a decimal number.\n");
        } else {
            decimal = atoi(input);
            printf("Binary: ");
            decimalToBinary(decimal, binary);
            printf("Binary representation: %s\n", binary);
            printf("Decimal: ");
            binaryToDecimal(binary);
            printf("%d\n", binaryToDecimal(binary));
        }
        printf("Do you want to convert another number? (1 for yes, 0 for no): ");
        scanf("%d", &choice);
    } while (choice == 1);
    return 0;
}