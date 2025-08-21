//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 4096

int isBinary(char *str, int len) {
    for (int i = 0; i < len; i++) {
        if (str[i]!= '0' && str[i]!= '1') {
            return 0;
        }
    }
    return 1;
}

int isDecimal(char *str, int len) {
    for (int i = 0; i < len; i++) {
        if (!isdigit(str[i])) {
            return 0;
        }
    }
    return 1;
}

int isHexadecimal(char *str, int len) {
    for (int i = 0; i < len; i++) {
        if (!isxdigit(str[i])) {
            return 0;
        }
    }
    return 1;
}

int isOctal(char *str, int len) {
    for (int i = 0; i < len; i++) {
        if (!isdigit(str[i]) && str[i]!= '7') {
            return 0;
        }
    }
    return 1;
}

int main() {
    char input[MAX_LENGTH];
    int length = 0;

    printf("Enter a binary, decimal, hexadecimal, or octal number: ");
    fgets(input, MAX_LENGTH, stdin);
    length = strlen(input);

    if (isBinary(input, length)) {
        printf("Binary representation: ");
        for (int i = 0; i < length; i++) {
            printf("%d", input[i] - '0');
        }
        printf("\n");
    } else if (isDecimal(input, length)) {
        printf("Decimal representation: ");
        for (int i = 0; i < length; i++) {
            printf("%d", input[i] - '0');
        }
        printf("\n");
    } else if (isHexadecimal(input, length)) {
        printf("Hexadecimal representation: ");
        for (int i = 0; i < length; i++) {
            if (isdigit(input[i])) {
                printf("%d", input[i] - '0');
            } else {
                printf("%c", input[i]);
            }
        }
        printf("\n");
    } else if (isOctal(input, length)) {
        printf("Octal representation: ");
        for (int i = 0; i < length; i++) {
            printf("%d", input[i] - '0');
        }
        printf("\n");
    } else {
        printf("Invalid input.\n");
    }

    return 0;
}