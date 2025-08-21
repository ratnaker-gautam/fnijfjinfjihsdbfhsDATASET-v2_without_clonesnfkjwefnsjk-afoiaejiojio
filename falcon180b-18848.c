//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 1000

// Function to convert decimal to hexadecimal
void dec_to_hex(int dec, char *hex) {
    int i = 0;
    int rem;
    char hex_digits[] = "0123456789ABCDEF";

    do {
        rem = dec % 16;
        hex[i++] = hex_digits[rem];
        dec /= 16;
    } while (dec!= 0);

    hex[i] = '\0';
    reverse(hex, i);
}

// Function to reverse a string
void reverse(char *str, int len) {
    char *start = str;
    char *end = str + len - 1;

    while (start < end) {
        char tmp = *start;
        *start++ = *end;
        *end-- = tmp;
    }
}

int main() {
    int choice;
    char input[MAX_LEN];
    char hex[MAX_LEN];

    do {
        printf("Enter your choice:\n");
        printf("1. Convert decimal to hexadecimal\n");
        printf("2. Convert hexadecimal to decimal\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter a decimal number: ");
            scanf("%s", input);
            dec_to_hex(atoi(input), hex);
            printf("Hexadecimal representation: %s\n", hex);
            break;
        case 2:
            printf("Enter a hexadecimal number: ");
            scanf("%s", input);
            printf("Decimal representation: %d\n", atoi(input));
            break;
        case 3:
            printf("Exiting...\n");
            break;
        default:
            printf("Invalid choice!\n");
            break;
        }
    } while (choice!= 3);

    return 0;
}