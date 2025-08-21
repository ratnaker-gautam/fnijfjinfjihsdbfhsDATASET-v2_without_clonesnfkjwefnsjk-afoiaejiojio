//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert decimal to hexadecimal
void dec_to_hex(int dec, char *hex) {
    int i = 0;
    char hex_digits[] = "0123456789ABCDEF";
    while (dec!= 0) {
        hex[i++] = hex_digits[dec % 16];
        dec /= 16;
    }
    hex[i] = '\0';
    reverse(hex);
}

// Function to reverse a string
void reverse(char *str) {
    int i = 0;
    int j = strlen(str) - 1;
    char temp;
    while (i < j) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
    }
}

int main() {
    char hex[100];
    int dec, i, n, choice;

    printf("Enter the number of decimal numbers to be converted to hexadecimal: ");
    scanf("%d", &n);

    printf("\nEnter %d decimal numbers:\n", n);

    for (i = 0; i < n; i++) {
        scanf("%d", &dec);
        dec_to_hex(dec, hex);
        printf("Hexadecimal equivalent of %d is %s\n", dec, hex);
    }

    printf("\nEnter 1 to continue or any other key to exit: ");
    scanf("%d", &choice);

    if (choice == 1) {
        main();
    } else {
        exit(0);
    }

    return 0;
}