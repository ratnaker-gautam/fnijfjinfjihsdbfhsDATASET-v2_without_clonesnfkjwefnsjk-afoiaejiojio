//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

int main() {
    char input[1000];
    int i, j, k, len, base;
    char *endptr;
    printf("Enter a hexadecimal number: ");
    fgets(input, sizeof(input), stdin);
    len = strlen(input);
    if (len == 0) {
        printf("Empty input!\n");
        return 0;
    }
    base = 0;
    for (i = 0; i < len; i++) {
        if (input[i] >= '0' && input[i] <= '9') {
            base = 10;
            break;
        } else if (input[i] >= 'A' && input[i] <= 'F') {
            base = 16;
            break;
        } else if (input[i] >= 'a' && input[i] <= 'f') {
            base = 16;
            break;
        } else {
            printf("Invalid input!\n");
            return 0;
        }
    }
    if (base == 0) {
        printf("Invalid input!\n");
        return 0;
    }
    for (i = 0; i < len; i++) {
        if (input[i] >= '0' && input[i] <= '9') {
            j = input[i] - '0';
        } else if (input[i] >= 'A' && input[i] <= 'F') {
            j = input[i] - 'A' + 10;
        } else if (input[i] >= 'a' && input[i] <= 'f') {
            j = input[i] - 'a' + 10;
        } else {
            printf("Invalid input!\n");
            return 0;
        }
        k = j * base;
        if (k >= 0 && k <= 255) {
            printf("%d ", k);
        } else {
            printf("Invalid input!\n");
            return 0;
        }
    }
    printf("\n");
    return 0;
}