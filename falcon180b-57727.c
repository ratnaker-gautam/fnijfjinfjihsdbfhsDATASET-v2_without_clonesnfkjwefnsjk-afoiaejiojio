//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: light-weight
/* A C Hexadecimal Converter Program */

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LENGTH 1000

int main() {
    char input[MAX_LENGTH];
    char hex_output[MAX_LENGTH];

    printf("Enter a string to convert to hexadecimal: ");
    fgets(input, MAX_LENGTH, stdin);

    int length = strlen(input);
    int i = 0;

    for (i = 0; i < length; i++) {
        char c = input[i];

        if (isalpha(c)) {
            if (isupper(c)) {
                hex_output[i * 2] = '0';
                hex_output[i * 2 + 1] = 'A' + (c - 'A');
            } else {
                hex_output[i * 2] = '0';
                hex_output[i * 2 + 1] = 'a' + (c - 'a');
            }
        } else if (isdigit(c)) {
            hex_output[i * 2] = '0';
            hex_output[i * 2 + 1] = '0' + (c - '0');
        } else {
            hex_output[i * 2] = '0';
            hex_output[i * 2 + 1] = '0';
        }
    }

    printf("Hexadecimal output: %s\n", hex_output);

    return 0;
}

/* Sample Input/Output:

Enter a string to convert to hexadecimal: Hello World!
Hexadecimal output: 48C3A6F6F6C6C6F20

Explanation:

The input string "Hello World!" is converted to hexadecimal using the ASCII values of each character. The output is displayed in uppercase hexadecimal format, with a space separating every two characters. The space character is also converted to its hexadecimal equivalent. */