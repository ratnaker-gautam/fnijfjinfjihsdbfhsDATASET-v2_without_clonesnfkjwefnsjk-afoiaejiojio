//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NUM_LENGTH 32

// Function to check if a string is a valid binary number
int is_binary(char *str) {
    for (int i = 0; str[i]!= '\0'; i++) {
        if (!isdigit(str[i]) && str[i]!= '0' && str[i]!= '1') {
            return 0;
        }
    }
    return 1;
}

// Function to convert a binary number to decimal
int binary_to_decimal(char *binary_str) {
    int decimal = 0;
    int power = 0;
    int length = strlen(binary_str);
    for (int i = length - 1; i >= 0; i--) {
        if (binary_str[i] == '1') {
            decimal += pow(2, power);
        }
        power++;
    }
    return decimal;
}

// Function to convert a decimal number to binary
void decimal_to_binary(int decimal, char *binary_str) {
    int remainder;
    int i = 0;
    while (decimal > 0) {
        remainder = decimal % 2;
        binary_str[i] = '0' + remainder;
        decimal /= 2;
        i++;
    }
    binary_str[i] = '\0';
    reverse(binary_str, i - 1);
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

// Function to print usage instructions
void print_usage(char *prog_name) {
    printf("Usage: %s [-b|-d] [number]\n", prog_name);
    printf("  -b: Convert decimal to binary\n");
    printf("  -d: Convert binary to decimal\n");
}

// Function to convert a number using the specified mode
void convert_number(char *mode, char *number_str) {
    int decimal = 0;
    char binary_str[MAX_NUM_LENGTH];
    if (strcmp(mode, "-b") == 0) {
        if (!is_binary(number_str)) {
            printf("Error: Invalid binary number\n");
            exit(1);
        }
        decimal = binary_to_decimal(number_str);
        printf("Decimal: %d\n", decimal);
        decimal_to_binary(decimal, binary_str);
        printf("Binary:   %s\n", binary_str);
    } else if (strcmp(mode, "-d") == 0) {
        if (!is_binary(number_str)) {
            printf("Error: Invalid binary number\n");
            exit(1);
        }
        decimal = binary_to_decimal(number_str);
        printf("Decimal: %d\n", decimal);
    } else {
        printf("Error: Invalid mode\n");
        exit(1);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        print_usage(argv[0]);
        exit(1);
    }
    char *mode = argv[1];
    char *number_str = argv[2];
    convert_number(mode, number_str);
    return 0;
}