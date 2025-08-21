//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

int main() {
    char input[100];
    int binary[100];
    int length = 0;
    int i = 0;
    int j = 0;
    int temp = 0;
    int flag = 0;
    int carry = 0;
    int base = 1;
    int decimal = 0;

    printf("Enter a binary number: ");
    fgets(input, sizeof(input), stdin);
    length = strlen(input);

    for (i = 0; i < length; i++) {
        if (!isdigit(input[i])) {
            printf("Invalid input.\n");
            exit(1);
        }
    }

    while (input[0] == '0' && length > 1) {
        for (i = 0; i < length - 1; i++) {
            input[i] = input[i + 1];
        }
        length--;
    }

    for (i = length - 1; i >= 0; i--) {
        binary[j++] = input[i] - '0';
    }

    decimal = binary[0];

    for (i = 1; i < length; i++) {
        temp = binary[i] * base + carry;
        if (temp > 9) {
            flag = 1;
            carry = temp / 10;
            temp = temp % 10;
        } else {
            flag = 0;
            carry = 0;
        }
        decimal = decimal * 2 + temp;
    }

    if (flag) {
        printf("Overflow.\n");
    } else {
        printf("Decimal: %d\n", decimal);
    }

    return 0;
}