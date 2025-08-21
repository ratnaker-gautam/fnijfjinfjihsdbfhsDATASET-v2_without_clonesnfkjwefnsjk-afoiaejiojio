//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NUM_LENGTH 64
#define MAX_BINARY_LENGTH 8 * MAX_NUM_LENGTH + 1

// Function to convert decimal to binary
char* dec_to_bin(int num) {
    char* binary = malloc(MAX_BINARY_LENGTH * sizeof(char));
    int i = 0;
    while (num > 0) {
        int rem = num % 2;
        binary[i++] = rem + '0';
        num /= 2;
    }
    binary[i] = '\0';
    reverse(binary);
    return binary;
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

// Function to check if input is a valid decimal number
int is_decimal(const char* input) {
    int i = 0;
    while (input[i]) {
        if (!isdigit(input[i])) {
            return 0;
        }
        i++;
    }
    return 1;
}

// Function to check if input is a valid binary number
int is_binary(const char* input) {
    int i = 0;
    while (input[i]) {
        if (!isdigit(input[i]) && input[i]!= '0' && input[i]!= '1') {
            return 0;
        }
        i++;
    }
    return 1;
}

int main() {
    char input[MAX_NUM_LENGTH];
    char binary[MAX_BINARY_LENGTH];
    while (1) {
        printf("Enter a decimal or binary number: ");
        scanf("%s", input);
        if (is_decimal(input)) {
            printf("Binary: %s\n", dec_to_bin(atoi(input)));
        } else if (is_binary(input)) {
            printf("Decimal: %d\n", strtol(input, NULL, 2));
        } else {
            printf("Invalid input\n");
        }
    }
    return 0;
}