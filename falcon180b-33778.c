//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BINARY_DIGITS 32

void binary_to_decimal(char binary[], int *decimal) {
    int i, j, k = 0;
    for (i = strlen(binary) - 1, j = 0; i >= 0; i--, j++) {
        if (binary[i] == '1') {
            *decimal += pow(2, j);
        }
    }
}

void decimal_to_binary(int decimal, char binary[]) {
    int remainder, quotient = decimal;
    int i = 0;
    while (quotient > 0) {
        remainder = quotient % 2;
        binary[i++] = remainder + '0';
        quotient /= 2;
    }
    binary[i] = '\0';
    reverse(binary);
}

void reverse(char s[]) {
    int i, j;
    char c;
    for (i = 0, j = strlen(s) - 1; i < j; i++, j--) {
        c = s[i];
        s[i] = s[j];
        s[j] = c;
    }
}

int main() {
    char binary[MAX_BINARY_DIGITS], decimal_binary[MAX_BINARY_DIGITS];
    int decimal, choice;

    do {
        printf("\nEnter 1 to convert decimal to binary\n");
        printf("Enter 2 to convert binary to decimal\n");
        printf("Enter 0 to exit\n");
        scanf("%d", &choice);

        if (choice == 0) {
            break;
        } else if (choice == 1) {
            printf("Enter the decimal number: ");
            scanf("%d", &decimal);
            sprintf(decimal_binary, "%d", decimal);
            binary_to_decimal(decimal_binary, &decimal);
            printf("The binary equivalent of %d is %s\n", decimal, binary);
        } else if (choice == 2) {
            printf("Enter the binary number: ");
            scanf("%s", binary);
            decimal_to_binary(atoi(binary), decimal_binary);
            printf("The decimal equivalent of %s is %d\n", binary, atoi(decimal_binary));
        }
    } while (1);

    return 0;
}