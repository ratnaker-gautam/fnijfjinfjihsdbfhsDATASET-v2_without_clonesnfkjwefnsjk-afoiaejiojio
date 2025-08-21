//MISTRAL-7B DATASET v1.0 Category: Binary Converter ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BIN_SIZE 256

void bin_to_dec(char *bin, int *dec) {
    *dec = 0;
    int pow = 0;

    for (int i = strlen(bin) - 1; i >= 0; i--) {
        if (bin[i] == '1')
            *dec += pow ? pow * 2 : 1;
        pow *= 2;
    }
}

void dec_to_bin(int dec, char *bin) {
    int i = 0;

    for (; dec > 0; dec /= 2) {
        bin[i++] = dec % 2 + '0';
    }

    for (; i < BIN_SIZE; i++)
        bin[i] = '0';

    bin[BIN_SIZE] = '\0';
    reverse_string(bin);
}

void reverse_string(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - 1 - i];
        str[len - 1 - i] = temp;
    }
}

int main() {
    char bin[BIN_SIZE];
    int dec;

    printf("Enter binary number: ");
    scanf("%s", bin);

    bin_to_dec(bin, &dec);

    printf("Decimal equivalent: %d\n", dec);

    dec_to_bin(dec, bin);

    printf("Binary equivalent: %s\n", bin);

    return 0;
}