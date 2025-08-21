//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_NUM_LEN 32

// Function to check if a string is a valid binary number
int is_binary(char* str) {
    int i, len = strlen(str);
    for (i = 0; i < len; i++) {
        if (str[i]!= '0' && str[i]!= '1') {
            return 0;
        }
    }
    return 1;
}

// Function to convert a binary number to decimal
int binary_to_decimal(char* str) {
    int len = strlen(str);
    int decimal = 0;
    int power = 0;
    for (int i = len - 1; i >= 0; i--) {
        if (str[i] == '1') {
            decimal += pow(2, power);
        }
        power++;
    }
    return decimal;
}

// Function to convert a decimal number to binary
char* decimal_to_binary(int decimal) {
    char* binary = malloc(MAX_NUM_LEN * sizeof(char));
    if (decimal == 0) {
        strcpy(binary, "0");
        return binary;
    }
    int quotient = decimal;
    int remainder = 0;
    int i = 0;
    while (quotient > 0) {
        remainder = quotient % 2;
        binary[i++] = remainder + '0';
        quotient /= 2;
    }
    binary[i] = '\0';
    reverse(binary, i - 1);
    return binary;
}

// Function to reverse a string
void reverse(char* str, int len) {
    char temp;
    for (int i = 0; i < len / 2; i++) {
        temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

int main() {
    char input[MAX_NUM_LEN];
    printf("Enter a binary number: ");
    scanf("%s", input);
    if (!is_binary(input)) {
        printf("Invalid binary number\n");
        return 1;
    }
    int decimal = binary_to_decimal(input);
    char* binary_str = decimal_to_binary(decimal);
    printf("Decimal: %d\n", decimal);
    printf("Binary: %s\n", binary_str);
    free(binary_str);
    return 0;
}