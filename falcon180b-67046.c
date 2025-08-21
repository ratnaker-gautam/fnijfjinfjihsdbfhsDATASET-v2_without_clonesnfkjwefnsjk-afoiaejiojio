//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int main() {
    char input[100];
    int i = 0;
    int j = 0;
    int len;
    char hex[200];
    char output[200];
    printf("Enter a string of hexadecimal numbers: ");
    fgets(input, 100, stdin);
    len = strlen(input);
    for (i = 0; i < len; i++) {
        if (isxdigit(input[i])) {
            if (isupper(input[i])) {
                hex[j] = input[i] - 65;
            } else if (islower(input[i])) {
                hex[j] = input[i] - 97;
            } else {
                hex[j] = input[i];
            }
            j++;
        } else {
            printf("Invalid input\n");
            exit(1);
        }
    }
    printf("Hexadecimal numbers: ");
    for (i = 0; i < j; i++) {
        printf("%c", hex[i]);
    }
    printf("\n");
    for (i = 0; i < j; i++) {
        if (hex[i] >= 48 && hex[i] <= 57) {
            output[i] = hex[i] + 48;
        } else if (hex[i] >= 65 && hex[i] <= 70) {
            output[i] = hex[i] + 55;
        } else if (hex[i] >= 97 && hex[i] <= 102) {
            output[i] = hex[i] + 87;
        }
    }
    printf("Decimal numbers: ");
    for (i = 0; i < j; i++) {
        printf("%c", output[i]);
    }
    printf("\n");
    return 0;
}