//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <errno.h>

#define MAX_LINE_SIZE 1024

// Function to convert binary to decimal
int binary_to_decimal(char* binary_num) {
    int decimal = 0, base = 1;
    int i;
    for (i = strlen(binary_num) - 1; i >= 0; i--) {
        if (binary_num[i] == '1') {
            decimal += base;
        }
        base *= 2;
    }
    return decimal;
}

// Function to convert decimal to binary
void decimal_to_binary(int decimal, char* binary_num) {
    int i = 0;
    while (decimal > 0) {
        binary_num[i] = (decimal % 2) + '0';
        decimal /= 2;
        i++;
    }
    binary_num[i] = '\0';
    reverse(binary_num);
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

int main() {
    char input_buffer[MAX_LINE_SIZE];
    char binary_num[MAX_LINE_SIZE];
    int decimal;
    while (fgets(input_buffer, MAX_LINE_SIZE, stdin)!= NULL) {
        if (strlen(input_buffer) > 0 && input_buffer[0]!= '\n') {
            int i;
            for (i = 0; i < strlen(input_buffer); i++) {
                if (!isdigit(input_buffer[i])) {
                    break;
                }
            }
            if (i == strlen(input_buffer)) {
                decimal = atoi(input_buffer);
                decimal_to_binary(decimal, binary_num);
                printf("Binary: %s\n", binary_num);
            } else {
                printf("Invalid input: %s\n", input_buffer);
            }
        }
    }
    return 0;
}