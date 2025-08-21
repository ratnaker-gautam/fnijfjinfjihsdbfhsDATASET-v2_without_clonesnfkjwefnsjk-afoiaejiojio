//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 1000

int main() {
    char input[MAX_INPUT_SIZE];
    int decimal_value = 0;
    int binary_value[32];
    int binary_index = 0;

    printf("Enter a decimal number: ");
    fgets(input, MAX_INPUT_SIZE, stdin);

    int input_length = strlen(input);

    if (input_length == 0) {
        printf("Invalid input!\n");
        return 1;
    }

    for (int i = 0; i < input_length; i++) {
        if (input[i]!= '0' && input[i]!= '1') {
            printf("Invalid input!\n");
            return 1;
        }
    }

    for (int i = 0; i < input_length; i++) {
        if (input[i] == '1') {
            decimal_value += pow(2, input_length - i - 1);
        }
    }

    for (int i = 0; i < 32; i++) {
        binary_value[i] = 0;
    }

    while (decimal_value > 0) {
        if (decimal_value % 2 == 1) {
            binary_value[binary_index] = 1;
        } else {
            binary_value[binary_index] = 0;
        }
        decimal_value /= 2;
        binary_index++;
    }

    printf("Binary representation: ");
    for (int i = binary_index - 1; i >= 0; i--) {
        printf("%d", binary_value[i]);
    }

    return 0;
}