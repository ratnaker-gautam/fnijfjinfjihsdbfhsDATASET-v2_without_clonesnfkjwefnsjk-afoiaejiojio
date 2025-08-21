//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

// Function to convert decimal to binary
void dec_to_bin(int dec, char *bin) {
    int i = 0;
    while (dec > 0) {
        bin[i++] = dec % 2 + '0';
        dec /= 2;
    }
    bin[i] = '\0';
    reverse(bin);
}

// Function to convert binary to decimal
int bin_to_dec(char *bin) {
    int dec = 0, i = 0;
    while (bin[i]!= '\0') {
        dec = dec * 2 + bin[i] - '0';
        i++;
    }
    return dec;
}

// Function to reverse a string
void reverse(char *str) {
    int i, j;
    char tmp;
    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        tmp = str[i];
        str[i] = str[j];
        str[j] = tmp;
    }
}

int main() {
    char input[MAX_SIZE];
    char binary[MAX_SIZE];
    int decimal;

    // Get input from user
    printf("Enter a decimal number: ");
    fgets(input, MAX_SIZE, stdin);

    // Convert decimal to binary
    dec_to_bin(atoi(input), binary);

    // Convert binary to decimal
    decimal = bin_to_dec(binary);

    // Print results
    printf("Decimal: %d\n", decimal);
    printf("Binary: %s\n", binary);

    return 0;
}