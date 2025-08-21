//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: creative
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to convert binary to decimal
int binaryToDecimal(char* binary) {
    int decimal = 0;
    int power = 0;
    int length = strlen(binary);

    // Iterate over each character in the binary string
    for (int i = length - 1; i >= 0; i--) {
        // If the character is 1, add 2^power to the decimal value
        if (binary[i] == '1') {
            decimal += pow(2, power);
        }
        // Increment the power
        power++;
    }
    return decimal;
}

// Function to convert decimal to binary
void decimalToBinary(int decimal, char* binary) {
    int remainder, quotient, i = 0;
    while (decimal!= 0) {
        remainder = decimal % 2;
        quotient = decimal / 2;
        binary[i++] = remainder + '0';
        decimal = quotient;
    }
    binary[i] = '\0';
    reverse(binary);
}

// Function to reverse a string
void reverse(char* str) {
    int length = strlen(str);
    for (int i = 0; i < length / 2; i++) {
        char temp = str[i];
        str[i] = str[length - i - 1];
        str[length - i - 1] = temp;
    }
}

int main() {
    char binary[100], decimal[100];
    int choice;

    do {
        printf("\nEnter your choice:\n1. Binary to Decimal\n2. Decimal to Binary\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter binary number: ");
                scanf("%s", binary);
                printf("Decimal equivalent: %d\n", binaryToDecimal(binary));
                break;
            case 2:
                printf("Enter decimal number: ");
                scanf("%s", decimal);
                decimalToBinary(atoi(decimal), binary);
                printf("Binary equivalent: %s\n", binary);
                break;
            case 3:
                printf("Exiting program...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice!= 3);

    return 0;
}