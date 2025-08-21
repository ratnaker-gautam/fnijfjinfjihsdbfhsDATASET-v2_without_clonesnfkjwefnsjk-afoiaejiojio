//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LENGTH 1000

void print_binary(unsigned int n) {
    char binary[MAX_LENGTH + 1];
    int i = 0;

    while (n > 0) {
        binary[i++] = (n & 1) + '0';
        n >>= 1;
    }

    binary[i] = '\0';
    printf("%s\n", binary);
}

int main() {
    char input[MAX_LENGTH + 1];
    printf("Enter a decimal number: ");
    fgets(input, MAX_LENGTH, stdin);

    int length = strlen(input);
    if (length == 0) {
        printf("Empty input\n");
        return 1;
    }

    int i = 0;
    while (isspace(input[i])) {
        i++;
    }

    if (i == length) {
        printf("Empty input\n");
        return 1;
    }

    unsigned int n = 0;
    for (; i < length; i++) {
        if (!isdigit(input[i])) {
            printf("Invalid input\n");
            return 1;
        }

        n = n * 10 + input[i] - '0';
    }

    print_binary(n);

    return 0;
}