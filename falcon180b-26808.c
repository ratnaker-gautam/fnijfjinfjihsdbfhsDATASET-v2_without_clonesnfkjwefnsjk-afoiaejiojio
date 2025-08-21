//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to convert binary to decimal
int binaryToDecimal(char *binary) {
    int decimal = 0, i = 0;
    while (binary[i]) {
        if (binary[i] == '1') {
            decimal += pow(2, strlen(binary) - 1 - i);
        }
        i++;
    }
    return decimal;
}

// Function to convert decimal to binary
void decimalToBinary(int decimal, char *binary) {
    int i = 0;
    while (decimal > 0) {
        binary[i++] = (decimal % 2) + '0';
        decimal /= 2;
    }
    binary[i] = '\0';
    reverse(binary, i - 1);
}

// Function to reverse a string
void reverse(char *str, int length) {
    char temp;
    int start = 0;
    for (int i = length - 1; i >= start; i--) {
        temp = str[i];
        str[i] = str[start];
        str[start++] = temp;
    }
}

int main() {
    char binary[100], decimal[100];
    int choice, decimalValue;
    printf("Welcome to the Binary Converter!\n");
    while (1) {
        printf("\n");
        printf("1. Convert Binary to Decimal\n");
        printf("2. Convert Decimal to Binary\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter a binary number: ");
                scanf("%s", binary);
                decimalValue = binaryToDecimal(binary);
                printf("The decimal equivalent is: %d\n", decimalValue);
                break;
            case 2:
                printf("Enter a decimal number: ");
                scanf("%d", &decimalValue);
                strcpy(binary, "");
                decimalToBinary(decimalValue, binary);
                printf("The binary equivalent is: %s\n", binary);
                break;
            case 3:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice, please try again.\n");
        }
    }
    return 0;
}