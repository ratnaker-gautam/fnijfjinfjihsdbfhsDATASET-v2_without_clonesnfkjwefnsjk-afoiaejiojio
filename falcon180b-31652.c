//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <locale.h>

#define MAX_NUM_LENGTH 32
#define MAX_BINARY_LENGTH 64

bool is_numeric(const char* str) {
    for (int i = 0; i < strlen(str); i++) {
        if (!isdigit(str[i])) {
            return false;
        }
    }
    return true;
}

void print_binary(int num) {
    char binary[MAX_BINARY_LENGTH];
    int binary_length = 0;
    int remainder;

    while (num > 0) {
        remainder = num % 2;
        binary[binary_length++] = remainder + '0';
        num /= 2;
    }

    for (int i = binary_length - 1; i >= 0; i--) {
        printf("%c", binary[i]);
    }
}

int main() {
    setlocale(LC_ALL, "");
    printf("Enter a decimal number: ");
    char input[MAX_NUM_LENGTH];
    fgets(input, MAX_NUM_LENGTH, stdin);

    if (!is_numeric(input)) {
        printf("Invalid input. Please enter a valid decimal number.\n");
        return 1;
    }

    int decimal = atoi(input);
    printf("Decimal number: %d\n", decimal);

    print_binary(decimal);
    printf("\n");

    return 0;
}