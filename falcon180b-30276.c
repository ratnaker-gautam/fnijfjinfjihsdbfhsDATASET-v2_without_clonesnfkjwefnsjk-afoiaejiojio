//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_NUM_SIZE 64

// Function to check if a string is a valid binary number
bool is_binary(const char* str) {
    for (int i = 0; i < strlen(str); i++) {
        if (str[i]!= '0' && str[i]!= '1') {
            return false;
        }
    }
    return true;
}

// Function to convert a binary number to decimal
int binary_to_decimal(const char* binary_str) {
    int decimal = 0;
    int power = 0;
    for (int i = strlen(binary_str) - 1; i >= 0; i--) {
        if (binary_str[i] == '1') {
            decimal += pow(2, power);
        }
        power++;
    }
    return decimal;
}

// Function to convert a decimal number to binary
void decimal_to_binary(int decimal, char* binary_str) {
    int power = 0;
    while (decimal > 0) {
        int rem = decimal % 2;
        binary_str[power++] = rem + '0';
        decimal /= 2;
    }
    binary_str[power] = '\0';
    reverse(binary_str);
}

// Function to reverse a string
void reverse(char* str) {
    int start = 0;
    int end = strlen(str) - 1;
    while (start < end) {
        char temp = str[start];
        str[start] = str[end];
        str[end] = temp;
        start++;
        end--;
    }
}

int main() {
    char binary_str[MAX_NUM_SIZE];
    char decimal_str[MAX_NUM_SIZE];
    int binary_decimal;
    int decimal_binary;

    printf("Enter a binary number: ");
    scanf("%s", binary_str);

    if (!is_binary(binary_str)) {
        printf("Invalid binary number.\n");
        return 1;
    }

    binary_decimal = binary_to_decimal(binary_str);
    sprintf(decimal_str, "%d", binary_decimal);

    printf("Binary to decimal conversion: %s -> %s\n", binary_str, decimal_str);

    decimal_to_binary(binary_decimal, binary_str);
    printf("Decimal to binary conversion: %s -> %s\n", decimal_str, binary_str);

    return 0;
}