//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

/* Function to convert hexadecimal to decimal */
int hex_to_dec(char hex[]) {
    int decimal = 0;
    int i = 0;
    while (hex[i]!= '\0') {
        if (isdigit(hex[i])) {
            decimal += hex[i] - '0';
        } else {
            switch (tolower(hex[i])) {
                case 'a':
                    decimal += 10;
                    break;
                case 'b':
                    decimal += 11;
                    break;
                case 'c':
                    decimal += 12;
                    break;
                case 'd':
                    decimal += 13;
                    break;
                case 'e':
                    decimal += 14;
                    break;
                case 'f':
                    decimal += 15;
                    break;
                default:
                    printf("Invalid hexadecimal character %c\n", hex[i]);
                    exit(1);
            }
        }
        i++;
    }
    return decimal;
}

/* Function to convert decimal to hexadecimal */
void dec_to_hex(int decimal, char hex[]) {
    int i = 0;
    while (decimal > 0) {
        hex[i++] = (decimal % 16) + (decimal % 16 < 10? '0' : 'a');
        decimal /= 16;
    }
    hex[i] = '\0';
    reverse(hex, i);
}

/* Function to reverse a string */
void reverse(char str[], int length) {
    int i, j;
    char temp;
    for (i = 0, j = length - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

int main() {
    char hex[100];
    int decimal;
    int choice;
    while (1) {
        printf("Enter your choice:\n1. Convert hexadecimal to decimal\n2. Convert decimal to hexadecimal\n3. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter hexadecimal number: ");
                scanf("%s", hex);
                decimal = hex_to_dec(hex);
                printf("Decimal: %d\n", decimal);
                break;
            case 2:
                printf("Enter decimal number: ");
                scanf("%d", &decimal);
                dec_to_hex(decimal, hex);
                printf("Hexadecimal: %s\n", hex);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }
    return 0;
}