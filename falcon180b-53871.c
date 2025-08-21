//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NUM_SIZE 1000

// Function to convert decimal to binary
void decimal_to_binary(int num, char* str) {
    int i = 0;
    while (num > 0) {
        str[i++] = (num % 2) + '0';
        num /= 2;
    }
    str[i] = '\0';
    reverse_string(str);
}

// Function to reverse a string
void reverse_string(char* str) {
    int i, j;
    char temp;
    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

// Function to convert binary to decimal
int binary_to_decimal(char* str) {
    int num = 0, base = 1;
    int i = strlen(str) - 1;
    while (i >= 0) {
        if (str[i] == '1') {
            num += base;
        }
        base *= 2;
        i--;
    }
    return num;
}

int main() {
    char decimal_str[MAX_NUM_SIZE], binary_str[MAX_NUM_SIZE];
    int decimal_num, binary_num;

    printf("Enter a decimal number: ");
    scanf("%s", decimal_str);

    // Validate input
    int i = 0;
    while (decimal_str[i]!= '\0') {
        if (decimal_str[i] < '0' || decimal_str[i] > '9') {
            printf("Invalid input.\n");
            return 1;
        }
        i++;
    }

    decimal_to_binary(atoi(decimal_str), binary_str);
    printf("Binary equivalent: %s\n", binary_str);

    binary_num = binary_to_decimal(binary_str);
    printf("Decimal equivalent: %d\n", binary_num);

    return 0;
}