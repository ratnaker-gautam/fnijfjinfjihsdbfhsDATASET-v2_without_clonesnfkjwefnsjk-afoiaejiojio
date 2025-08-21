//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1024

// Function to convert hexadecimal string to binary
void hex_to_bin(char *hex, char *bin) {
    int i, j;
    for (i = 0, j = 0; i < strlen(hex); i++) {
        if (isxdigit(hex[i])) {
            if (isdigit(hex[i])) {
                bin[j] = hex[i] - '0';
            } else {
                bin[j] = toupper(hex[i]) - 'A' + 10;
            }
            j++;
        }
    }
    bin[j] = '\0';
}

// Function to convert binary string to hexadecimal
void bin_to_hex(char *bin, char *hex) {
    int i, j;
    for (i = 0, j = 0; i < strlen(bin); i++) {
        if (isdigit(bin[i])) {
            sprintf(&hex[j], "%c", bin[i]);
            j++;
        } else {
            sprintf(&hex[j], "%c", bin[i] + 'A' - 10);
            j += 2;
        }
    }
    hex[j] = '\0';
}

int main() {
    char input_line[MAX_LINE_SIZE];
    char hex_output[MAX_LINE_SIZE];
    char bin_output[MAX_LINE_SIZE];

    printf("Enter a hexadecimal string: ");
    fgets(input_line, MAX_LINE_SIZE, stdin);

    hex_to_bin(input_line, bin_output);
    bin_to_hex(bin_output, hex_output);

    printf("Hexadecimal: %s\n", hex_output);
    printf("Binary: %s\n", bin_output);

    return 0;
}