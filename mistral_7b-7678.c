//MISTRAL-7B DATASET v1.0 Category: Binary Converter ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BINARY_LEN 50

void die(const char *message) {
    printf("\n%s\n", message);
    exit(1);
}

int binary_to_decimal(const char *binary) {
    int decimal = 0, i = 0, power = 0;

    while (binary[i] != '\0') {
        if (binary[i] != '0' && binary[i] != '1') {
            die("You entered a non-binary digit!\n");
        }
        decimal += (binary[i] - '0') * pow(2, power);
        power++;
        i++;
    }

    return decimal;
}

int main() {
    char binary[MAX_BINARY_LEN];

    printf("Enter a binary number: ");
    fgets(binary, sizeof(binary), stdin);

    binary[strcspn(binary, "\n")] = '\0'; // Remove newline character

    if (strlen(binary) > MAX_BINARY_LEN) {
        die("Binary number too long!\n");
    }

    for (int i = 0; binary[i] != '\0'; i++) {
        if (binary[i] < '0' || binary[i] > '1') {
            die("You entered a non-binary digit!\n");
        }
    }

    int decimal = binary_to_decimal(binary);

    printf("\n%s\n", "Oh my goodness gracious me! The binary number you entered, 0b");
    printf("%s,", binary);
    printf(" is equivalent to the decimal number %d!\n", decimal);

    return 0;
}