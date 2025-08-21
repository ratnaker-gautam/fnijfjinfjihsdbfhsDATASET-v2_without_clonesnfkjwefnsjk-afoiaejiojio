//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 1000

int main(int argc, char *argv[]) {
    char input[MAX_SIZE];
    int i = 0;
    int j = 0;
    int len = 0;
    int is_binary = 1;
    int decimal = 0;
    int binary[MAX_SIZE];
    int binary_len = 0;

    printf("Enter a binary number: ");
    fgets(input, MAX_SIZE, stdin);
    len = strlen(input);

    // check if input is a binary number
    for (i = 0; i < len; i++) {
        if (!isdigit(input[i]) && input[i]!= '0' && input[i]!= '1') {
            is_binary = 0;
            break;
        }
    }

    if (!is_binary) {
        printf("Invalid input. Please enter a binary number.\n");
        return 1;
    }

    // convert binary to decimal
    for (i = 0; i < len; i++) {
        if (input[i] == '1') {
            decimal += pow(2, len - i - 1);
        }
    }

    // convert decimal to binary
    while (decimal > 0) {
        binary[binary_len++] = decimal % 2;
        decimal /= 2;
    }

    // print binary number
    for (i = binary_len - 1; i >= 0; i--) {
        printf("%d", binary[i]);
    }

    return 0;
}