//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NUM_LEN 32
#define BIN_LEN 8

void bin_to_dec(char* bin, int* dec) {
    int i = 0, j = 0, power = 0;
    while (bin[i]!= '\0') {
        *dec += (bin[i] - '0') * pow(2, power);
        power++;
        i++;
    }
}

void dec_to_bin(int dec, char* bin) {
    int i = 0, j = 0, rem;
    while (dec!= 0) {
        rem = dec % 2;
        bin[i++] = rem + '0';
        dec /= 2;
    }
    bin[i] = '\0';
    reverse(bin, bin + i);
}

void reverse(char* str, char* end) {
    char* start = str;
    while (start < end) {
        char temp = *start;
        *start = *end;
        *end = temp;
        start++;
        end--;
    }
}

int main() {
    char num[MAX_NUM_LEN];
    char bin[BIN_LEN];
    int dec;

    printf("Enter a decimal number: ");
    scanf("%s", num);

    bin_to_dec(num, &dec);
    dec_to_bin(dec, bin);

    printf("Binary equivalent: %s\n", bin);

    return 0;
}