//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_INPUT_SIZE 1000
#define MAX_OUTPUT_SIZE 1000

int main(int argc, char *argv[]) {
    char input[MAX_INPUT_SIZE];
    char output[MAX_OUTPUT_SIZE];
    int input_len = 0;
    int output_len = 0;
    bool is_binary = false;

    printf("Enter a binary number: ");
    fgets(input, MAX_INPUT_SIZE, stdin);
    input_len = strlen(input);

    if (input_len == 0) {
        printf("Error: Empty input.\n");
        return 1;
    }

    for (int i = 0; i < input_len; i++) {
        if (!isdigit(input[i])) {
            is_binary = true;
            break;
        }
    }

    if (!is_binary) {
        printf("Error: Input is not binary.\n");
        return 1;
    }

    for (int i = 0; i < input_len - 1; i++) {
        if (input[i] == '1') {
            strcat(output, "1");
            output_len++;
        } else {
            strcat(output, "0");
            output_len++;
        }
    }

    strcat(output, "0");
    output_len++;

    printf("Binary number: %s\n", output);
    printf("Decimal number: %d\n", atoi(output));

    return 0;
}