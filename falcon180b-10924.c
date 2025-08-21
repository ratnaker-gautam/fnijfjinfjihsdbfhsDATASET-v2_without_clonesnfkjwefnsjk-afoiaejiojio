//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

int main() {

    char input[MAX_LENGTH];
    char output[MAX_LENGTH];
    int i, j, hexValue, decimalValue;

    printf("Enter a hexadecimal color code: ");
    fgets(input, MAX_LENGTH, stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Check if input is valid
    if (strlen(input)!= 7 ||!isxdigit(input[0]) ||!isxdigit(input[1]) ||!isxdigit(input[2]) ||!isxdigit(input[3]) ||!isxdigit(input[4]) ||!isxdigit(input[5]) ||!isxdigit(input[6])) {
        printf("Invalid input.\n");
        return 1;
    }

    // Convert hexadecimal to decimal
    for (i = 0, j = 0; i < 6; i += 2, j += 3) {
        hexValue = 0;
        if (input[i] >= '0' && input[i] <= '9') {
            hexValue += input[i] - '0';
        } else if (input[i] >= 'A' && input[i] <= 'F') {
            hexValue += input[i] - 'A' + 10;
        } else if (input[i] >= 'a' && input[i] <= 'f') {
            hexValue += input[i] - 'a' + 10;
        }
        hexValue = hexValue * 16;
        if (input[i + 1] >= '0' && input[i + 1] <= '9') {
            hexValue += input[i + 1] - '0';
        } else if (input[i + 1] >= 'A' && input[i + 1] <= 'F') {
            hexValue += input[i + 1] - 'A' + 10;
        } else if (input[i + 1] >= 'a' && input[i + 1] <= 'f') {
            hexValue += input[i + 1] - 'a' + 10;
        }
        decimalValue = hexValue;
        sprintf(&output[j], "%d", decimalValue);
    }
    output[j] = '\0';

    printf("RGB value: %s\n", output);

    return 0;
}