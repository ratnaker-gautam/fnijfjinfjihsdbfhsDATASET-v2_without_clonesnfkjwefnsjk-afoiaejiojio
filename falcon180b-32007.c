//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NUM_SIZE 100

int main(int argc, char *argv[]) {
    char num[MAX_NUM_SIZE], result[MAX_NUM_SIZE * 3];
    int len, i, j, base;
    char *endptr;

    if (argc!= 2) {
        printf("Usage: %s <number>\n", argv[0]);
        return 1;
    }

    strcpy(num, argv[1]);
    len = strlen(num);

    // Check if the input is a valid integer
    if (len == 0 || num[0] == '0' && len > 1) {
        printf("Invalid input. Please enter a non-zero integer.\n");
        return 1;
    }

    base = 10;
    if (num[0] == '0') {
        base = 8;
    }

    for (i = 0, j = 0; i < len; i++) {
        if (num[i] == '1' || num[i] == '0') {
            result[j++] = num[i];
        } else {
            printf("Invalid input. Please enter a binary number.\n");
            return 1;
        }
    }

    result[j] = '\0';
    reverse(result);

    printf("Binary: %s\n", result);
    printf("Decimal: %d\n", strtol(result, &endptr, base));
    printf("Hexadecimal: %s\n", strtol(result, &endptr, 16));
    printf("Octal: %s\n", strtol(result, &endptr, 8));

    return 0;
}

// Function to reverse a string
void reverse(char *str) {
    int len = strlen(str);
    char *start = str;
    char *end = str + len - 1;

    while (start < end) {
        char temp = *start;
        *start = *end;
        *end = temp;
        start++;
        end--;
    }
}