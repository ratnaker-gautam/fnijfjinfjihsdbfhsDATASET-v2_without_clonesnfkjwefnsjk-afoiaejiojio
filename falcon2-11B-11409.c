//Falcon2-11B DATASET v1.0 Category: Binary Converter ; Style: retro
#include <stdio.h>
#include <stdlib.h>

#define MAX_LENGTH 1000

void binary_to_ascii(char* binary, char* ascii) {
    int i = 0, j = 0;
    char ch = '0';

    while (i < strlen(binary)) {
        if (binary[i] == '1') {
            ascii[j++] = ch;
        }

        ch = (ch == '0')? '1' : '0';
        i++;
    }

    ascii[j] = '\0';
}

void ascii_to_binary(char* ascii, char* binary) {
    int i = 0, j = 0;
    char ch = '0';

    while (i < strlen(ascii)) {
        if (ascii[i] == '0') {
            binary[j++] = '1';
        } else {
            binary[j++] = '0';
        }

        i++;
    }

    binary[j] = '\0';
}

int main() {
    char binary[MAX_LENGTH];
    char ascii[MAX_LENGTH];

    printf("Enter a binary number: ");
    fgets(binary, sizeof(binary), stdin);

    binary_to_ascii(binary, ascii);
    printf("Binary to ASCII: %s\n", ascii);

    ascii_to_binary(ascii, binary);
    printf("ASCII to Binary: %s\n", binary);

    return 0;
}