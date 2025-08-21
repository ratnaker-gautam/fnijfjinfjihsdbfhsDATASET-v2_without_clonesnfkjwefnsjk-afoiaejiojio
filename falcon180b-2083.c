//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_HEX_LENGTH 1000
#define MAX_BIN_LENGTH (MAX_HEX_LENGTH * 4)

int main() {
    char hex_str[MAX_HEX_LENGTH];
    char bin_str[MAX_BIN_LENGTH];
    int i, j, len;

    printf("Enter a hexadecimal string: ");
    fgets(hex_str, MAX_HEX_LENGTH, stdin);
    len = strlen(hex_str);

    if (len == 0) {
        printf("Empty string! ");
        return 0;
    }

    for (i = 0; i < len; i++) {
        if (!isxdigit(hex_str[i])) {
            printf("Invalid hexadecimal string! ");
            return 0;
        }
    }

    len = strlen(hex_str);
    j = 0;
    for (i = 0; i < len; i++) {
        if (isdigit(hex_str[i])) {
            bin_str[j] = hex_str[i] - '0';
        } else {
            switch (tolower(hex_str[i])) {
                case 'a':
                    bin_str[j] = 10;
                    break;
                case 'b':
                    bin_str[j] = 11;
                    break;
                case 'c':
                    bin_str[j] = 12;
                    break;
                case 'd':
                    bin_str[j] = 13;
                    break;
                case 'e':
                    bin_str[j] = 14;
                    break;
                case 'f':
                    bin_str[j] = 15;
                    break;
                default:
                    printf("Invalid hexadecimal string! ");
                    return 0;
            }
        }
        j++;
    }

    printf("Hexadecimal string: %s\n", hex_str);
    printf("Binary string: ");
    for (i = 0; i < j; i++) {
        printf("%d", bin_str[i]);
    }
    printf("\n");

    return 0;
}