//MISTRAL-7B DATASET v1.0 Category: Hexadecimal Converter ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUFFER_SIZE 1024

void reverse_string(char* str) {
    int start = 0;
    int end = strlen(str) - 1;
    char temp;

    while (start < end) {
        temp = str[start];
        str[start] = str[end];
        str[end] = temp;
        start++;
        end--;
    }
}

int hexadecimal_to_decimal(char* hex_string) {
    int decimal = 0;
    int power = 0;

    reverse_string(hex_string);

    for (int i = 0; hex_string[i] != '\0'; i++) {
        if (isdigit(hex_string[i])) {
            decimal += (hex_string[i] - '0') * pow(16, power);
        } else if (isalpha(hex_string[i])) {
            decimal += (hex_string[i] - 'A' + 10) * pow(16, power);
        }
        power++;
    }

    reverse_string(hex_string);

    return decimal;
}

int main() {
    char hex_string[BUFFER_SIZE];

    printf("Enter a hexadecimal number: ");
    fgets(hex_string, BUFFER_SIZE, stdin);
    hex_string[strcspn(hex_string, "\n")] = '\0';

    if (strlen(hex_string) % 2 == 1) {
        hex_string[strlen(hex_string)] = '0';
        hex_string[strlen(hex_string) + 1] = '\0';
    }

    printf("The decimal equivalent of %s is %d.\n", hex_string, hexadecimal_to_decimal(hex_string));

    return 0;
}