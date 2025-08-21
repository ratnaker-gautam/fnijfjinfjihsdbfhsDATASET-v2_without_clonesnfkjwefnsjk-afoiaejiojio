//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 1000

// Function to check if input is a valid binary number
int is_binary(char* input) {
    int i = 0;
    while (input[i]) {
        if (input[i]!= '0' && input[i]!= '1') {
            return 0;
        }
        i++;
    }
    return 1;
}

// Function to convert binary to decimal
int binary_to_decimal(char* binary) {
    int decimal = 0;
    int power = 0;
    int i = strlen(binary) - 1;
    while (i >= 0) {
        if (binary[i] == '1') {
            decimal += pow(2, power);
        }
        power++;
        i--;
    }
    return decimal;
}

// Function to convert decimal to binary
void decimal_to_binary(int decimal, char* binary) {
    int i = 0;
    while (decimal > 0) {
        binary[i] = (decimal % 2) + '0';
        decimal /= 2;
        i++;
    }
    binary[i] = '\0';
    reverse(binary, i - 1);
}

// Function to reverse a string
void reverse(char* str, int length) {
    char temp;
    for (int i = 0; i < length / 2; i++) {
        temp = str[i];
        str[i] = str[length - i - 1];
        str[length - i - 1] = temp;
    }
}

int main() {
    char input[MAX_INPUT_LENGTH];
    char binary[MAX_INPUT_LENGTH];
    int decimal;
    int choice;

    do {
        printf("Enter a binary number: ");
        fgets(input, MAX_INPUT_LENGTH, stdin);
        if (is_binary(input)) {
            decimal = binary_to_decimal(input);
            printf("Decimal equivalent: %d\n", decimal);
            printf("Binary equivalent: ");
            decimal_to_binary(decimal, binary);
            printf("%s\n", binary);
        } else {
            printf("Invalid input. Please enter a binary number.\n");
        }
        printf("Do you want to convert another number? (Y/N): ");
        scanf(" %c", &choice);
    } while (choice == 'Y' || choice == 'y');

    return 0;
}