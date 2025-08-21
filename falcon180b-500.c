//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_DIGITS 64

// Function to calculate the number of digits in a given binary number
int count_digits(const char* binary) {
    int count = 0;
    while (*binary) {
        if (*binary == '1' || *binary == '0') {
            count++;
        }
        binary++;
    }
    return count;
}

// Function to convert a binary number to decimal
int binary_to_decimal(const char* binary) {
    int decimal = 0;
    int power = 0;
    int count = 0;

    while (*binary) {
        if (*binary == '1') {
            decimal += (int)pow(2, power);
        }
        power++;
        binary++;
    }

    return decimal;
}

// Function to convert a decimal number to binary
void decimal_to_binary(int decimal, char* binary) {
    int power = 0;
    int count = 0;

    while (decimal > 0) {
        if (decimal % 2 == 1) {
            binary[count++] = '1';
        } else {
            binary[count++] = '0';
        }
        decimal /= 2;
    }

    binary[count] = '\0';
    reverse_string(binary);
}

// Function to reverse a string
void reverse_string(char* str) {
    int length = strlen(str);
    char* start = str;
    char* end = str + length - 1;

    while (start < end) {
        char temp = *start;
        *start = *end;
        *end = temp;
        start++;
        end--;
    }
}

// Function to print a binary number with leading zeros
void print_binary(const char* binary) {
    int count = count_digits(binary);
    int i;

    for (i = 0; i < MAX_DIGITS - count; i++) {
        printf("0");
    }

    printf("%s\n", binary);
}

int main() {
    char binary[MAX_DIGITS];
    char decimal_binary[MAX_DIGITS];
    int decimal;

    printf("Enter a binary number: ");
    scanf("%s", binary);

    int binary_length = count_digits(binary);

    if (binary_length == 0) {
        printf("Invalid binary number\n");
        return 1;
    }

    decimal = binary_to_decimal(binary);

    sprintf(decimal_binary, "%d", decimal);
    decimal_to_binary(decimal, binary);

    printf("Decimal: %s\n", decimal_binary);
    printf("Binary: ");
    print_binary(binary);

    return 0;
}