//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_DIGITS 32

int main(int argc, char *argv[]) {
    char input[MAX_DIGITS];
    int decimal = 0, i = 0, j = 0;
    char binary[MAX_DIGITS];

    printf("Enter a decimal number: ");
    fgets(input, MAX_DIGITS, stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Convert input to uppercase
    for (i = 0; i < strlen(input); i++) {
        input[i] = toupper(input[i]);
    }

    // Check if input is valid
    if (strlen(input) > MAX_DIGITS || strspn(input, "0123456789")!= strlen(input)) {
        printf("Invalid input.\n");
        return 1;
    }

    // Convert decimal to binary
    while (decimal <= 0) {
        decimal = 0;
        for (i = 0; i < strlen(input); i++) {
            if (input[i] >= '0' && input[i] <= '9') {
                decimal = decimal * 10 + input[i] - '0';
            } else {
                printf("Invalid input.\n");
                return 1;
            }
        }
        j = 0;
        while (decimal > 0) {
            binary[j++] = (decimal % 2) + '0';
            decimal /= 2;
        }
        for (i = j - 1; i >= 0; i--) {
            printf("%c", binary[i]);
        }
        printf("\n");
    }

    return 0;
}