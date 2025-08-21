//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: irregular
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_SIZE 10000

int main(int argc, char *argv[]) {
    char input_str[MAX_SIZE];
    char *hex_str;
    int len, i, j;
    bool valid_input = true;

    printf("Enter a string: ");
    fgets(input_str, MAX_SIZE, stdin);
    len = strlen(input_str);

    // check for invalid characters
    for (i = 0; i < len; i++) {
        if (!isprint(input_str[i])) {
            printf("Invalid character found.\n");
            valid_input = false;
            break;
        }
    }

    if (!valid_input) {
        return 1;
    }

    // convert string to uppercase
    for (i = 0; i < len; i++) {
        input_str[i] = toupper(input_str[i]);
    }

    // convert string to hexadecimal
    hex_str = malloc(len * 2 + 1);
    if (hex_str == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    for (i = 0, j = 0; i < len; i++) {
        if (isdigit(input_str[i])) {
            sprintf(&hex_str[j], "%02X", input_str[i] - '0');
        } else if (isalpha(input_str[i])) {
            sprintf(&hex_str[j], "%02X", input_str[i] - 'A' + 10);
        } else {
            sprintf(&hex_str[j], "%02X", input_str[i]);
        }
        j += 2;
    }

    printf("Hexadecimal representation: %s\n", hex_str);

    free(hex_str);
    return 0;
}