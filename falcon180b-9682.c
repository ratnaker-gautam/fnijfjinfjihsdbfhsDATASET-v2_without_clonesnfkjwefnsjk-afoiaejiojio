//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

int isHex(char c);

int main(int argc, char *argv[]) {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH];

    printf("Welcome to the Cyberpunk Hexadecimal Converter!\n");
    printf("Enter a string of up to %d characters:\n", MAX_LENGTH - 1);
    fgets(input, MAX_LENGTH, stdin);

    int length = strlen(input);
    int hexLength = 0;

    for (int i = 0; i < length; i++) {
        if (isHex(input[i])) {
            hexLength++;
        }
    }

    if (hexLength == length) {
        printf("The input string is already in hexadecimal.\n");
    } else {
        for (int i = 0; i < length; i++) {
            if (isHex(input[i])) {
                sprintf(&output[i * 2], "%02X", (unsigned char)input[i]);
            } else {
                sprintf(&output[i * 2], "%c", input[i]);
            }
        }

        printf("Hexadecimal representation:\n%s\n", output);
    }

    return 0;
}

int isHex(char c) {
    if (isdigit(c) || (c >= 'A' && c <= 'F') || (c >= 'a' && c <= 'f')) {
        return 1;
    } else {
        return 0;
    }
}