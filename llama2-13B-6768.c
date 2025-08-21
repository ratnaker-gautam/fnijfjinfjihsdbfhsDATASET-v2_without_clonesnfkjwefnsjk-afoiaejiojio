//LLAMA2-13B DATASET v1.0 Category: Binary Converter ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_INPUT_LEN 1024
#define MAX_OUTPUT_LEN 1024

void binary_to_decimal(char *input, int *decimal) {
    int i, j, count = 0;
    long long int num = 0;

    for (i = 0; input[i] != '\0'; i++) {
        if (input[i] == '1') {
            num = (num << 1) + 1;
            count++;
        } else if (input[i] == '0') {
            num <<= 1;
        }
    }

    *decimal = count;

    return num;
}

void decimal_to_binary(int decimal, char *output) {
    int i, j, count = 0;
    long long int num = 0;

    while (decimal != 0) {
        count++;
        num = (num << 1) + (decimal % 2);
        decimal /= 2;
    }

    while (count-- > 0) {
        output[i] = (num % 2) + '0';
        num >>= 1;
        i++;
    }

    output[i] = '\0';
}

int main() {
    char input[MAX_INPUT_LEN] = "11010110";
    int decimal;
    char output[MAX_OUTPUT_LEN] = "";

    binary_to_decimal(input, &decimal);
    decimal_to_binary(decimal, output);

    printf("Decimal: %d\n", decimal);
    printf("Binary: %s\n", output);

    return 0;
}