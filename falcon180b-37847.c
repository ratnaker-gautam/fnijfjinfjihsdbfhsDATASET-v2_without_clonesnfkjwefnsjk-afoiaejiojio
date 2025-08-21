//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 100

int main() {
    char input[MAX_INPUT_LENGTH];
    int i;

    printf("Enter a hexadecimal number: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);

    // remove newline character
    input[strcspn(input, "\n")] = '\0';

    for (i = 0; i < strlen(input); i++) {
        if (!isxdigit(input[i])) {
            printf("Invalid character found!\n");
            exit(1);
        }
    }

    printf("Hexadecimal number: %s\n", input);

    int decimal = 0;
    int power = 0;
    int length = strlen(input);

    // loop through each character in input
    for (i = length - 1; i >= 0; i--) {
        if (isdigit(input[i])) {
            decimal += (input[i] - '0') * pow(16, power);
        } else {
            switch (toupper(input[i])) {
                case 'A':
                    decimal += 10 * pow(16, power);
                    break;
                case 'B':
                    decimal += 11 * pow(16, power);
                    break;
                case 'C':
                    decimal += 12 * pow(16, power);
                    break;
                case 'D':
                    decimal += 13 * pow(16, power);
                    break;
                case 'E':
                    decimal += 14 * pow(16, power);
                    break;
                case 'F':
                    decimal += 15 * pow(16, power);
                    break;
                default:
                    printf("Invalid character found!\n");
                    exit(1);
            }
        }
        power++;
    }

    printf("Decimal number: %d\n", decimal);

    return 0;
}