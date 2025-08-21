//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert decimal to binary
void decimal_to_binary(int decimal, char binary[33]) {
    int i = 0;
    while (decimal > 0) {
        binary[i] = decimal % 2 + '0';
        decimal /= 2;
        i++;
    }
    binary[i] = '\0';
    reverse_string(binary);
}

// Function to reverse a string
void reverse_string(char str[33]) {
    int i = 0, j = strlen(str) - 1;
    while (i < j) {
        char temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
    }
}

// Function to convert binary to decimal
int binary_to_decimal(char binary[33]) {
    int decimal = 0, power = 0;
    while (binary[power]!= '\0') {
        if (binary[power] == '1') {
            decimal += pow(2, strlen(binary) - power - 1);
        }
        power++;
    }
    return decimal;
}

int main() {
    char binary[33];
    int decimal, choice;

    do {
        printf("Enter your choice:\n");
        printf("1. Decimal to Binary\n");
        printf("2. Binary to Decimal\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter a decimal number: ");
                scanf("%d", &decimal);
                decimal_to_binary(decimal, binary);
                printf("Binary equivalent: %s\n", binary);
                break;
            case 2:
                printf("Enter a binary number: ");
                scanf("%s", binary);
                printf("Decimal equivalent: %d\n", binary_to_decimal(binary));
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