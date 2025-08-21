//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NUM_LENGTH 32
#define MAX_BIN_LENGTH (MAX_NUM_LENGTH * 8 + 1)

void print_binary(char* binary, int size) {
    for (int i = size - 1; i >= 0; i--) {
        printf("%c", binary[i]);
    }
}

void convert_to_binary(char* num, char* binary) {
    int num_length = strlen(num);
    int binary_length = MAX_BIN_LENGTH;
    int carry = 0;

    for (int i = num_length - 1; i >= 0; i--) {
        int digit = num[i] - '0';
        int sum = digit + carry;
        binary[binary_length - 1] = sum % 2 + '0';
        carry = sum / 2;
        binary_length--;
    }

    while (carry > 0) {
        int sum = carry % 2;
        binary[binary_length - 1] = sum + '0';
        carry /= 2;
        binary_length--;
    }
}

void main() {
    char num[MAX_NUM_LENGTH];
    char binary[MAX_BIN_LENGTH];

    printf("Enter a decimal number: ");
    fgets(num, MAX_NUM_LENGTH, stdin);

    if (strlen(num) == 0) {
        printf("Invalid input.\n");
        exit(1);
    }

    for (int i = 0; i < strlen(num); i++) {
        if (!isdigit(num[i])) {
            printf("Invalid input.\n");
            exit(1);
        }
    }

    convert_to_binary(num, binary);

    printf("Binary representation: ");
    print_binary(binary, strlen(binary));

    printf("\n");
}