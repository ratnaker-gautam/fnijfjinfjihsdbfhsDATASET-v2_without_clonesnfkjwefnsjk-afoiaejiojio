//Code Llama-13B DATASET v1.0 Category: Hexadecimal Converter ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LENGTH 1024

int main() {
    char input[MAX_INPUT_LENGTH];
    char output[MAX_INPUT_LENGTH];
    int input_length;
    int output_length;

    printf("Enter a hexadecimal number: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);
    input_length = strlen(input);

    if (input_length == 0) {
        printf("Invalid input.\n");
        return 1;
    }

    if (input[input_length - 1] == '\n') {
        input[input_length - 1] = '\0';
        input_length--;
    }

    output_length = hex_to_dec(input, output);

    printf("Decimal value: %s\n", output);

    return 0;
}

int hex_to_dec(char* hex, char* dec) {
    int i, j;
    int dec_value = 0;
    int hex_value;

    for (i = 0; i < strlen(hex); i++) {
        if (hex[i] >= '0' && hex[i] <= '9') {
            hex_value = hex[i] - '0';
        } else if (hex[i] >= 'A' && hex[i] <= 'F') {
            hex_value = hex[i] - 'A' + 10;
        } else if (hex[i] >= 'a' && hex[i] <= 'f') {
            hex_value = hex[i] - 'a' + 10;
        } else {
            return 0;
        }

        dec_value += hex_value * (int)pow(16, strlen(hex) - i - 1);
    }

    sprintf(dec, "%d", dec_value);

    return strlen(dec);
}