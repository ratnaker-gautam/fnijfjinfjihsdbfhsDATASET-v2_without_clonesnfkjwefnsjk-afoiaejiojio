//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int main() {
    char hex[1000];
    char bin[1000];
    int i, j, len, spaces;
    char *ptr;

    // get hexadecimal string from user
    printf("Enter a hexadecimal number: ");
    fgets(hex, 1000, stdin);
    len = strlen(hex);

    // check if hexadecimal string is valid
    for (i = 0; i < len; i++) {
        if (!isxdigit(hex[i])) {
            printf("Error: Invalid hexadecimal string!\n");
            return 1;
        }
    }

    // convert hexadecimal string to binary string
    for (i = 0, j = 0; i < len; i++) {
        if (isxdigit(hex[i])) {
            if (isupper(hex[i])) {
                bin[j] = hex[i] - 'A' + 10;
            } else {
                bin[j] = hex[i] - 'a' + 10;
            }
            j++;
        }
    }

    // add leading zeros to binary string
    spaces = 8 - (j % 8);
    for (i = 0; i < spaces; i++) {
        bin[j++] = '0';
    }

    // print binary string
    printf("Binary string: ");
    for (i = 0; i < j; i++) {
        printf("%c", bin[i]);
    }
    printf("\n");

    return 0;
}