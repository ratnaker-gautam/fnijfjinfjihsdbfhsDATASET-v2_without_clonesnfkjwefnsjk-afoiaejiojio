//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 100
#define MAX_OUTPUT_SIZE 500

// Function for converting decimal to binary
void decimal_to_binary(int decimal, char* binary) {
    int i = 0;
    int remainder;
    while (decimal > 0) {
        remainder = decimal % 2;
        binary[i] = remainder + '0';
        decimal /= 2;
        i++;
    }
    binary[i] = '\0';
    reverse(binary, i);
}

// Function for converting binary to decimal
int binary_to_decimal(char* binary) {
    int decimal = 0;
    int i = 0;
    int power = 1;
    while (binary[i]!= '\0') {
        decimal += (binary[i] - '0') * power;
        power *= 10;
        i++;
    }
    return decimal;
}

// Function for reversing a string
void reverse(char* str, int length) {
    char temp;
    for (int i = 0; i < length / 2; i++) {
        temp = str[i];
        str[i] = str[length - i - 1];
        str[length - i - 1] = temp;
    }
}

int main() {
    char input[MAX_INPUT_SIZE];
    char binary[MAX_OUTPUT_SIZE];
    printf("Enter a decimal number: ");
    scanf("%s", input);
    decimal_to_binary(atoi(input), binary);
    printf("Binary equivalent: %s\n", binary);
    printf("Decimal equivalent: %d\n", binary_to_decimal(binary));
    return 0;
}