//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_INPUT_LENGTH 1000

int main() {
    char input[MAX_INPUT_LENGTH];
    char hex[MAX_INPUT_LENGTH*3];
    int i = 0;
    int j = 0;
    bool validInput = true;

    printf("Enter a string to convert to hexadecimal: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0';

    for (i = 0; i < strlen(input); i++) {
        if (!isprint(input[i])) {
            validInput = false;
            break;
        }
    }

    if (!validInput) {
        printf("Invalid input. Only printable characters are allowed.\n");
        return 1;
    }

    for (i = 0; i < strlen(input); i++) {
        char c = tolower(input[i]);

        if (c >= '0' && c <= '9') {
            sprintf(&hex[j], "%02X", c - '0');
            j += 2;
        } else if (c >= 'a' && c <= 'f') {
            sprintf(&hex[j], "%02X", c - 'a' + 10);
            j += 2;
        } else {
            validInput = false;
            break;
        }
    }

    if (!validInput) {
        printf("Invalid input. Only hexadecimal characters are allowed.\n");
        return 1;
    }

    printf("Hexadecimal representation: %s\n", hex);

    return 0;
}