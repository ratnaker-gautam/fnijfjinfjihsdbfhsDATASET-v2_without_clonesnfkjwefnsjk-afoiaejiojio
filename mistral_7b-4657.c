//MISTRAL-7B DATASET v1.0 Category: Hexadecimal Converter ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 100

void print_hex(unsigned char hex) {
    if (hex < 10) {
        printf("0%x", hex);
    } else {
        printf("%x", hex);
    }
}

void convert_hex_to_decimal(char hex[]) {
    unsigned int decimal = 0;
    int power = 0;

    for (int i = strlen(hex) - 1; i >= 0; i--) {
        unsigned char digit = toupper(hex[i]);

        if ((digit >= '0' && digit <= '9') || (digit >= 'A' && digit <= 'F')) {
            decimal += (digit <= '9') ? (digit - '0') : (digit - 'A' + 10);
            power++;
        }

        decimal *= 16 << power;
        power--;
    }

    printf("Decimal: %u\n", decimal);
}

int main() {
    char hex[MAX_INPUT_SIZE];
    printf("Enter a hexadecimal number: ");
    fgets(hex, MAX_INPUT_SIZE, stdin);
    hex[strcspn(hex, "\n")] = '\0';

    if (strlen(hex) > MAX_INPUT_SIZE - 1) {
        printf("Input too long! Max input size is %d.\n", MAX_INPUT_SIZE);
        return 1;
    }

    if (strlen(hex) % 2 == 1) {
        printf("Invalid hexadecimal number. Hexadecimal numbers must have an even number of digits.\n");
        return 1;
    }

    printf("Hexadecimal: ");
    for (int i = 0; i < strlen(hex) / 2; i++) {
        print_hex((unsigned char) strtol(&hex[2 * i], NULL, 16));
        if (i != strlen(hex) / 2 - 1) {
            printf(":");
        }
    }
    printf("\n");

    convert_hex_to_decimal(hex);

    return 0;
}