//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>
#include <ctype.h>
#include <locale.h>
#include <stdbool.h>

// Define the maximum number of digits allowed in the binary representation
#define MAX_DIGITS 32

// Function to convert a decimal number to binary
void decimal_to_binary(int decimal, char* binary) {
    int i = 0;
    while (decimal > 0) {
        binary[i++] = (decimal % 2) + '0';
        decimal = decimal / 2;
    }
    binary[i] = '\0';
    reverse(binary);
}

// Function to reverse a string
void reverse(char* str) {
    int i, j;
    char temp;
    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

// Function to print a binary number with leading zeros
void print_binary(char* binary) {
    int i, j;
    for (i = strlen(binary) - 1, j = 0; i >= 0; i--, j++) {
        printf("%c", binary[i]);
        if (j < MAX_DIGITS - strlen(binary))
            printf("0");
    }
}

// Main function
int main() {
    int decimal;
    char binary[MAX_DIGITS];

    // Prompt the user to enter a decimal number
    printf("Enter a decimal number: ");
    scanf("%d", &decimal);

    // Convert the decimal number to binary
    decimal_to_binary(decimal, binary);

    // Print the binary number with leading zeros
    printf("\nBinary representation: ");
    print_binary(binary);

    return 0;
}