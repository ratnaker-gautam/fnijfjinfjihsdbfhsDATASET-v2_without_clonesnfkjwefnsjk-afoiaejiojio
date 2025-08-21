//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1000

// Function to convert binary to decimal
int binaryToDecimal(char *binary) {
    int decimal = 0, i = 0, j = strlen(binary) - 1;
    while (i <= j) {
        if (binary[i] == '1') {
            decimal += pow(2, j - i);
        }
        i++;
        j--;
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
    reverse(binary);
}

// Function to reverse a string
void reverse(char *str) {
    int i = 0, j = strlen(str) - 1;
    while (i < j) {
        char temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
    }
}

int main() {
    char binary[MAX_LENGTH];
    char decimal[MAX_LENGTH];
    int choice, decimalValue;

    // Menu-driven program
    do {
        printf("\nMENU:\n");
        printf("1. Binary to Decimal\n2. Decimal to Binary\n3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
        case 1:
            printf("Enter a binary number (up to %d characters): ", MAX_LENGTH - 1);
            scanf("%s", binary);
            decimalValue = binaryToDecimal(binary);
            printf("Decimal equivalent: %d\n", decimalValue);
            break;
        case 2:
            printf("Enter a decimal number (up to %d digits): ", MAX_LENGTH - 1);
            scanf("%s", decimal);
            decimalToBinary(atoi(decimal), binary);
            printf("Binary equivalent: %s\n", binary);
            break;
        case 3:
            printf("Exiting...\n");
            break;
        default:
            printf("Invalid choice! Please try again.\n");
        }
    } while (choice!= 3);

    return 0;
}