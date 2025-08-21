//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 1000

void convert_to_hex(char* str, char* hex);
int is_valid_input(char* str);

int main() {
    char input[MAX_SIZE];
    char hex[MAX_SIZE];

    printf("Enter a string to convert to hexadecimal: ");
    fgets(input, MAX_SIZE, stdin);

    if (is_valid_input(input)) {
        convert_to_hex(input, hex);
        printf("Hexadecimal representation of the input string is: %s\n", hex);
    } else {
        printf("Invalid input. Please enter a valid string.\n");
    }

    return 0;
}

void convert_to_hex(char* str, char* hex) {
    int i, j;

    for (i = 0, j = 0; str[i]!= '\0'; i++) {
        if (isdigit(str[i])) {
            sprintf(&hex[j], "%02X", str[i]);
            j += 2;
        } else if (isupper(str[i])) {
            sprintf(&hex[j], "%02X", str[i] - 55);
            j += 2;
        } else if (islower(str[i])) {
            sprintf(&hex[j], "%02X", str[i] - 48);
            j += 2;
        } else {
            sprintf(&hex[j], "%c", str[i]);
            j++;
        }
    }

    hex[j] = '\0';
}

int is_valid_input(char* str) {
    int i;

    for (i = 0; str[i]!= '\0'; i++) {
        if (!isprint(str[i])) {
            return 0;
        }
    }

    return 1;
}