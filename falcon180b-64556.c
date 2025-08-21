//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <math.h>

int main() {
    char hex[100], buffer[100];
    int i, j, len, hexlen, decimal;
    bool valid;

    printf("Enter a hexadecimal number: ");
    fgets(buffer, 100, stdin);

    len = strlen(buffer);
    hexlen = 0;
    for (i = 0; i < len; i++) {
        if (isxdigit(buffer[i])) {
            hex[hexlen++] = tolower(buffer[i]);
        } else {
            printf("Invalid input: %c\n", buffer[i]);
            return 1;
        }
    }

    valid = true;
    for (i = 0; i < hexlen; i++) {
        if (i == 0 && hex[i] == '0') {
            valid = false;
            break;
        }
        if (hex[i] < '0' || hex[i] > '9' || hex[i] < 'a' || hex[i] > 'f') {
            valid = false;
            break;
        }
    }

    if (!valid) {
        printf("Invalid hexadecimal number\n");
        return 1;
    }

    decimal = 0;
    for (i = hexlen - 1, j = 0; i >= 0; i--, j++) {
        if (hex[i] >= '0' && hex[i] <= '9') {
            decimal += hex[i] - '0';
        } else if (hex[i] >= 'a' && hex[i] <= 'f') {
            decimal += hex[i] - 'a' + 10;
        } else {
            printf("Invalid hexadecimal number\n");
            return 1;
        }
        decimal *= 16;
    }

    printf("Decimal equivalent: %d\n", decimal);

    return 0;
}