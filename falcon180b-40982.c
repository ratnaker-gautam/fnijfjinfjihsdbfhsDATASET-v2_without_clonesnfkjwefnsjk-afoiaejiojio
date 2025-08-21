//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: satisfied
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#define MAX_SIZE 1000

int isHex(char c);

int main() {
    char input[MAX_SIZE];
    int i, j, len, num_digits;
    printf("Enter a hexadecimal number: ");
    fgets(input, MAX_SIZE, stdin);
    len = strlen(input);
    for (i = 0; i < len; i++) {
        if (!isHex(input[i])) {
            printf("Error: Invalid hexadecimal number\n");
            return 0;
        }
    }
    for (i = 0, j = 0; i < len; i++, j++) {
        if (i % 2 == 0 && input[i] >= 'A' && input[i] <= 'F') {
            num_digits = (int)input[i] - 55;
        } else if (i % 2 == 1 && input[i] >= 'A' && input[i] <= 'F') {
            num_digits = (int)input[i] - 55;
            j++;
        } else if (i % 2 == 0 && input[i] >= 'a' && input[i] <= 'f') {
            num_digits = (int)input[i] - 87;
        } else if (i % 2 == 1 && input[i] >= 'a' && input[i] <= 'f') {
            num_digits = (int)input[i] - 87;
            j++;
        } else {
            num_digits = (int)input[i] - 48;
        }
        if (num_digits > 9) {
            printf("Error: Invalid hexadecimal number\n");
            return 0;
        }
        printf("%d", num_digits);
    }
    return 0;
}

int isHex(char c) {
    if (c >= '0' && c <= '9') {
        return 1;
    } else if (c >= 'A' && c <= 'F') {
        return 1;
    } else if (c >= 'a' && c <= 'f') {
        return 1;
    } else {
        return 0;
    }
}