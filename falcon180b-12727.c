//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SIZE 1000

// Function to check if a given string is a valid binary number
bool is_binary(char* str) {
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        if (str[i]!= '0' && str[i]!= '1') {
            return false;
        }
    }
    return true;
}

// Function to convert binary to decimal
int binary_to_decimal(char* bin_str) {
    int decimal = 0;
    int power = 0;
    int len = strlen(bin_str);
    for (int i = len - 1; i >= 0; i--) {
        if (bin_str[i] == '1') {
            decimal += pow(2, power);
        }
        power++;
    }
    return decimal;
}

// Function to convert decimal to binary
void decimal_to_binary(int decimal, char* bin_str) {
    int power = 0;
    int remainder;
    while (decimal > 0) {
        remainder = decimal % 2;
        bin_str[power] = remainder + '0';
        decimal /= 2;
        power++;
    }
    bin_str[power] = '\0';
    reverse_string(bin_str);
}

// Function to reverse a given string
void reverse_string(char* str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

int main() {
    char binary_str[MAX_SIZE];
    char decimal_str[MAX_SIZE];

    printf("Enter a binary number: ");
    scanf("%s", binary_str);

    if (!is_binary(binary_str)) {
        printf("Invalid binary number!\n");
        return 1;
    }

    int decimal = binary_to_decimal(binary_str);
    printf("Decimal equivalent: %d\n", decimal);

    decimal_to_binary(decimal, decimal_str);
    printf("Binary equivalent: %s\n", decimal_str);

    return 0;
}