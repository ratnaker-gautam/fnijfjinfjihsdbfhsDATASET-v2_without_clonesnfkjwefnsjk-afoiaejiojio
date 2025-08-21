//MISTRAL-7B DATASET v1.0 Category: Binary Converter ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define MAX_DECIMAL_INPUT 32
#define MAX_BINARY_OUTPUT 32

void check_input(int decimal) {
    if (decimal < 0 || decimal > INT_MAX) {
        printf("Invalid input! Please enter a decimal number between 0 and %d.\n", INT_MAX);
        exit(EXIT_FAILURE);
    }
}

void binary_to_string(int binary, char *str, int length) {
    int i = 0;
    for (; i < length; i++) {
        str[i] = (binary % 2 == 0) ? '0' : '1';
        binary /= 2;
    }
    str[i] = '\0';
    reverse_string(str, length);
}

void reverse_string(char *str, int length) {
    int i = 0;
    char temp;
    for (; i < length / 2; i++) {
        temp = str[i];
        str[i] = str[length - i - 1];
        str[length - i - 1] = temp;
    }
}

void print_binary(char *binary) {
    printf("The binary representation of the decimal number is: ");
    puts(binary);
}

int main() {
    int decimal;
    char binary[MAX_BINARY_OUTPUT + 1];

    printf("Enter a decimal number: ");
    scanf("%d", &decimal);
    check_input(decimal);

    binary_to_string(decimal, binary, sizeof(binary) / sizeof(binary[0]));
    print_binary(binary);

    return EXIT_SUCCESS;
}