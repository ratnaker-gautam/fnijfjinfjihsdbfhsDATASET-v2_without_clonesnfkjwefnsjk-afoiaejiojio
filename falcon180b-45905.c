//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define SIZE 1000

char str[SIZE];
int len;

int hexToDec(char c) {
    if (c >= '0' && c <= '9') {
        return c - '0';
    } else if (c >= 'A' && c <= 'F') {
        return c - 'A' + 10;
    } else if (c >= 'a' && c <= 'f') {
        return c - 'a' + 10;
    } else {
        return -1;
    }
}

void readInput() {
    printf("Enter a string: ");
    fgets(str, SIZE, stdin);
    len = strlen(str);

    for (int i = 0; i < len; i++) {
        if (!isxdigit(str[i])) {
            printf("Invalid input. Please enter a hexadecimal string.\n");
            exit(1);
        }
    }
}

void calculateChecksum() {
    int sum = 0;

    for (int i = 0; i < len; i += 2) {
        int a = hexToDec(str[i]);
        int b = hexToDec(str[i + 1]);

        if (a == -1 || b == -1) {
            printf("Invalid input. Please enter a hexadecimal string.\n");
            exit(1);
        }

        sum += (a << 4) | b;
    }

    printf("Checksum: %02X\n", sum);
}

int main() {
    readInput();
    calculateChecksum();

    return 0;
}