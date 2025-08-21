//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_BUFFER 1000

// function to convert decimal to hexadecimal
char* decimal_to_hexadecimal(int decimal, char* hexadecimal) {
    char buffer[MAX_BUFFER];
    char* result = buffer;
    const char hex_digits[] = "0123456789ABCDEF";
    int i = 0;

    // convert decimal to hexadecimal
    while (decimal!= 0) {
        int remainder = decimal % 16;
        if (remainder < 10) {
            result[i] = remainder + '0';
        } else {
            result[i] = hex_digits[remainder];
        }
        decimal /= 16;
        i++;
    }

    // reverse the string
    while (i > 0) {
        char temp = result[0];
        result[0] = result[i - 1];
        result[i - 1] = temp;
        i--;
    }

    // copy the result to the output buffer
    strncpy(hexadecimal, result, MAX_BUFFER);

    return hexadecimal;
}

int main() {
    char input[MAX_BUFFER];
    char output[MAX_BUFFER];

    // prompt the user for input
    printf("Enter a decimal number: ");
    fgets(input, MAX_BUFFER, stdin);

    // trim the input string
    input[strcspn(input, "\n")] = '\0';

    // convert the input to an integer
    int decimal = atoi(input);

    // convert the decimal to hexadecimal
    decimal_to_hexadecimal(decimal, output);

    // print the result
    printf("The hexadecimal representation of %d is: %s\n", decimal, output);

    return 0;
}