//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_NUM_LENGTH 64
#define MAX_BIN_LENGTH (MAX_NUM_LENGTH * 8)

void get_binary(char* binary, int num, int length) {
    int i = 0;
    while (num > 0) {
        binary[i] = num % 2 + '0';
        num /= 2;
        i++;
    }
    while (i < length) {
        binary[i] = '0';
        i++;
    }
    binary[length] = '\0';
}

int main() {
    char num_str[MAX_NUM_LENGTH];
    char binary_str[MAX_BIN_LENGTH];
    int num_len, binary_len;

    printf("Enter a decimal number: ");
    fgets(num_str, MAX_NUM_LENGTH, stdin);
    num_len = strlen(num_str);

    if (num_len == 0) {
        printf("Error: Empty input.\n");
        return 1;
    }

    for (int i = 0; i < num_len; i++) {
        if (!isdigit(num_str[i])) {
            printf("Error: Invalid input.\n");
            return 1;
        }
    }

    int num = atoi(num_str);
    get_binary(binary_str, num, MAX_BIN_LENGTH);

    printf("Binary representation: %s\n", binary_str);

    return 0;
}