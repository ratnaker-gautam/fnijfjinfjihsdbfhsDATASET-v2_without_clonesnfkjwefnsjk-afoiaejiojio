//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 1000000 // Maximum size of input string

int main(int argc, char *argv[]) {
    char input[MAX_SIZE];
    int i, j, len, binary[MAX_SIZE];
    char *endptr;

    printf("Enter a decimal number: ");
    fgets(input, MAX_SIZE, stdin);
    len = strlen(input);

    // Remove leading/trailing whitespaces
    for (i = 0; i < len; i++) {
        if (!isspace(input[i])) {
            strncpy(input, &input[i], len - i);
            len -= i;
            break;
        }
    }

    // Check if input is valid
    if (len == 0 || input[0] == '\0') {
        printf("Invalid input.\n");
        return 1;
    }

    // Convert decimal to binary
    for (i = 0, j = 0; i < len; i++) {
        if (isdigit(input[i])) {
            binary[j++] = input[i] - '0';
        } else {
            printf("Invalid input.\n");
            return 1;
        }
    }

    // Reverse the binary number
    for (i = 0, j = strlen(input) - 1; i < j; i++, j--) {
        char temp = binary[i];
        binary[i] = binary[j];
        binary[j] = temp;
    }

    // Print the binary number
    printf("Binary number: ");
    for (i = 0; i < strlen(input); i++) {
        printf("%d", binary[i]);
    }
    printf("\n");

    return 0;
}