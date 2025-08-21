//Falcon2-11B DATASET v1.0 Category: Binary Converter ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_LENGTH 100
#define BINARY_LENGTH 32

int convert_to_binary(char *binary, int decimal) {
    int i, j;
    int length = decimal < 0? -decimal : decimal;
    int binary_length = length / 10 + 1;
    binary_length = binary_length > BINARY_LENGTH? BINARY_LENGTH : binary_length;
    for (i = 0; i < binary_length; i++) {
        binary[i] = '0';
    }
    binary[binary_length] = '\0';
    for (i = 0; i < length; i++) {
        int digit = 0;
        int power = binary_length - 1;
        while (power >= 0) {
            if (length - i < 10) {
                break;
            }
            digit += (int) ((length - i) % 10) * pow(2, power);
            length -= 10;
            i++;
            power--;
        }
        binary[i] = (char) (digit + 48);
    }
    return binary_length;
}

int main() {
    char decimal[MAX_LENGTH];
    char binary[MAX_LENGTH];
    int length;
    printf("Enter a decimal number: ");
    fgets(decimal, MAX_LENGTH, stdin);
    length = strlen(decimal);
    if (length > MAX_LENGTH) {
        printf("Invalid input.\n");
        return 1;
    }
    length = convert_to_binary(binary, atoi(decimal));
    printf("Binary representation: %s\n", binary);
    return 0;
}