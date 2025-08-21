//Falcon2-11B DATASET v1.0 Category: Hexadecimal Converter ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>

int main() {
    char hexadecimal[16];
    int binary[16];
    int length;

    printf("Enter a hexadecimal number: ");
    fgets(hexadecimal, sizeof(hexadecimal), stdin);

    length = strlen(hexadecimal);

    for (int i = 0; i < length; i++) {
        if (hexadecimal[i] >= '0' && hexadecimal[i] <= '9') {
            binary[i] = hexadecimal[i] - '0';
        } else if (hexadecimal[i] >= 'A' && hexadecimal[i] <= 'F') {
            binary[i] = hexadecimal[i] - 'A' + 10;
        } else if (hexadecimal[i] >= 'a' && hexadecimal[i] <= 'f') {
            binary[i] = hexadecimal[i] - 'a' + 10;
        } else {
            printf("Invalid hexadecimal character: %c\n", hexadecimal[i]);
            return 1;
        }
    }

    printf("Binary representation: ");
    for (int i = length - 1; i >= 0; i--) {
        printf("%d", binary[i]);
    }
    printf("\n");

    printf("Enter a binary number: ");
    fgets(binary, sizeof(binary), stdin);

    length = strlen(binary);

    for (int i = 0; i < length; i++) {
        if (binary[i] == '1') {
            hexadecimal[i] = '1';
        } else if (binary[i] == '0') {
            hexadecimal[i] = '0';
        } else {
            printf("Invalid binary character: %c\n", binary[i]);
            return 1;
        }
    }

    printf("Hexadecimal representation: ");
    for (int i = length - 1; i >= 0; i--) {
        printf("%c", hexadecimal[i]);
    }
    printf("\n");

    return 0;
}