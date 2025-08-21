//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

// Function to check if a given string is a binary number
int is_binary(char *str) {
    int i = 0;
    while (str[i]!= '\0') {
        if (!isdigit(str[i]) && str[i]!= '0' && str[i]!= '1') {
            return 0;
        }
        i++;
    }
    return 1;
}

// Function to convert binary to decimal
int binary_to_decimal(char *binary) {
    int i = 0, j = 1, decimal = 0;
    while (binary[i]!= '\0') {
        if (binary[i] == '1') {
            decimal += j;
        }
        i++;
        j *= 2;
    }
    return decimal;
}

// Function to convert decimal to binary
void decimal_to_binary(int decimal, char *binary) {
    int i = 0, j = 0;
    while (decimal > 0) {
        if (decimal % 2 == 1) {
            binary[i] = '1';
        } else {
            binary[i] = '0';
        }
        decimal /= 2;
        i++;
    }
    binary[i] = '\0';
    reverse(binary, i);
}

// Function to reverse a string
void reverse(char *str, int length) {
    char temp;
    for (int i = 0; i < length / 2; i++) {
        temp = str[i];
        str[i] = str[length - i - 1];
        str[length - i - 1] = temp;
    }
}

int main() {
    char binary[MAX_LENGTH], decimal[MAX_LENGTH];
    int choice, decimal_num;

    printf("Welcome to the Binary Converter\n");
    printf("1. Convert Binary to Decimal\n");
    printf("2. Convert Decimal to Binary\n");
    printf("3. Exit\n");

    while (1) {
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter a binary number: ");
                scanf("%s", binary);

                if (is_binary(binary)) {
                    decimal_num = binary_to_decimal(binary);
                    printf("Decimal equivalent: %d\n", decimal_num);
                } else {
                    printf("Invalid binary number\n");
                }
                break;

            case 2:
                printf("Enter a decimal number: ");
                scanf("%d", &decimal_num);

                decimal_to_binary(decimal_num, decimal);
                printf("Binary equivalent: %s\n", decimal);
                break;

            case 3:
                printf("Exiting program\n");
                exit(0);

            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}