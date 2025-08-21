//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <math.h>

#define MAX_LINE_LEN 100
#define MAX_NUM_LEN 64
#define MAX_NUM_DIGITS 32

int hex_to_dec(char hex_num[]);

int main() {
    char input[MAX_LINE_LEN];
    char hex_num[MAX_NUM_LEN];
    int dec_num;
    int i, j;

    printf("Enter a hexadecimal number: ");
    fgets(input, MAX_LINE_LEN, stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Copy input to hex_num
    strcpy(hex_num, input);

    // Convert hex_num to uppercase
    for (i = 0; i < strlen(hex_num); i++) {
        if (isalpha(hex_num[i])) {
            hex_num[i] = toupper(hex_num[i]);
        }
    }

    // Check if hex_num is a valid hexadecimal number
    if (!is_valid_hex(hex_num)) {
        printf("Invalid hexadecimal number!\n");
        return 1;
    }

    // Convert hex_num to decimal
    dec_num = hex_to_dec(hex_num);

    // Print the decimal equivalent
    printf("Decimal equivalent: %d\n", dec_num);
    return 0;
}

int hex_to_dec(char hex_num[]) {
    int dec_num = 0;
    int i;

    // Check if hex_num is a valid hexadecimal number
    if (!is_valid_hex(hex_num)) {
        printf("Invalid hexadecimal number!\n");
        return 0;
    }

    // Convert hex_num to decimal
    for (i = strlen(hex_num) - 1; i >= 0; i--) {
        if (isdigit(hex_num[i])) {
            dec_num += hex_num[i] - '0';
        } else if (isalpha(hex_num[i])) {
            dec_num += hex_num[i] - 'A' + 10;
        } else {
            printf("Invalid hexadecimal number!\n");
            return 0;
        }
    }

    return dec_num;
}

int is_valid_hex(char hex_num[]) {
    int i;

    for (i = 0; i < strlen(hex_num); i++) {
        if (!isxdigit(hex_num[i])) {
            return 0;
        }
    }

    return 1;
}