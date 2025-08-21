//MISTRAL-7B DATASET v1.0 Category: Binary Converter ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_BINARY_SIZE 100
#define BASE 2
#define ERROR -1

typedef struct binary_number {
    int size;
    char binary[MAX_BINARY_SIZE];
} binary_number;

void reverse_string(char *str, int length) {
    int start = 0;
    int end = length - 1;
    char temp;

    while (start < end) {
        temp = str[start];
        str[start] = str[end];
        str[end] = temp;
        start++;
        end--;
    }
}

void itob(binary_number bin, int *decimal) {
    int i = 0;
    int decimal_value = 0;
    int power = 0;

    for (i = bin.size - 1; i >= 0; i--) {
        if (bin.binary[i] == '1') {
            decimal_value += pow(BASE, power);
        }
        power++;
    }

    *decimal = decimal_value;
}

void print_binary_number(binary_number bin) {
    if (bin.size == 0) {
        printf("Empty binary number");
        return;
    }

    printf("Binary number: ");
    reverse_string(bin.binary, bin.size);
    printf("%s\n", bin.binary);

    int decimal;
    itob(bin, &decimal);
    printf("Decimal equivalent: %d\n", decimal);
}

void get_binary_number(binary_number *bin) {
    int i = 0;
    char c;

    printf("Enter binary number: ");

    bin->size = 0;

    while ((c = getchar()) != '\n') {
        if (isdigit(c) || c == '.' || (c >= 'A' && c <= 'F') || (c >= 'a' && c <= 'f')) {
            bin->binary[bin->size] = c;
            bin->size++;
        } else {
            printf("Invalid character: %c. Please enter a valid binary number.\n", c);
            get_binary_number(bin);
            break;
        }
    }

    bin->binary[bin->size] = '\0';
}

int main(void) {
    binary_number bin;

    get_binary_number(&bin);
    print_binary_number(bin);

    return EXIT_SUCCESS;
}