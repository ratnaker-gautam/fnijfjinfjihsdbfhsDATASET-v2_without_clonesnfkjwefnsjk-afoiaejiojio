//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// Function to convert decimal to binary
void decimalToBinary(int decimal, char binary[]) {
    int i = 0;
    int remainder;

    while (decimal > 0) {
        remainder = decimal % 2;
        binary[i] = remainder + '0';
        decimal = decimal / 2;
        i++;
    }

    binary[i] = '\0';
    reverse(binary, i);
}

// Function to reverse a string
void reverse(char s[], int len) {
    char temp;
    int start = 0;
    int end = len - 1;

    while (start < end) {
        temp = s[start];
        s[start] = s[end];
        s[end] = temp;
        start++;
        end--;
    }
}

// Function to convert binary to decimal
int binaryToDecimal(char binary[]) {
    int decimal = 0;
    int i = 0;
    int power = 0;

    while (binary[i]!= '\0') {
        if (binary[i] == '1') {
            decimal += pow(2, power);
        }
        power++;
        i++;
    }

    return decimal;
}

int main() {
    char binary[100];
    char choice;
    int decimal;

    do {
        printf("Enter 1 to convert decimal to binary\n");
        printf("Enter 2 to convert binary to decimal\n");
        printf("Enter your choice: ");
        scanf("%c", &choice);

        switch (choice) {
            case '1':
                printf("Enter a decimal number: ");
                scanf("%d", &decimal);
                decimalToBinary(decimal, binary);
                printf("Binary equivalent: %s\n", binary);
                break;

            case '2':
                printf("Enter a binary number: ");
                scanf("%s", binary);
                printf("Decimal equivalent: %d\n", binaryToDecimal(binary));
                break;

            default:
                printf("Invalid choice!\n");
        }

        printf("Do you want to continue? (y/n): ");
        scanf("%c", &choice);
    } while (choice == 'y' || choice == 'Y');

    return 0;
}