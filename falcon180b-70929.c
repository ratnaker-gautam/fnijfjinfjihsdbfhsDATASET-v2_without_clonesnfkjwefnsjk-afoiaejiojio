//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: random
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LENGTH 100

int main() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH * 8];
    int length, i, j;

    printf("Enter a binary number: ");
    fgets(input, MAX_LENGTH, stdin);
    length = strlen(input);

    for (i = 0, j = 0; i < length; i++) {
        if (isdigit(input[i])) {
            output[j++] = input[i];
        } else if (input[i] == 'b' || input[i] == 'B') {
            output[j++] = '1';
            output[j++] = '0';
        } else if (input[i] == 'c' || input[i] == 'C') {
            output[j++] = '1';
            output[j++] = '1';
        } else if (input[i] == 'd' || input[i] == 'D') {
            output[j++] = '1';
            output[j++] = '0';
            output[j++] = '0';
        } else if (input[i] == 'e' || input[i] == 'E') {
            output[j++] = '1';
            output[j++] = '1';
            output[j++] = '0';
        } else if (input[i] == 'f' || input[i] == 'F') {
            output[j++] = '1';
            output[j++] = '1';
            output[j++] = '1';
        } else {
            printf("Invalid input\n");
            return 1;
        }
    }

    printf("Binary number: ");
    for (i = 0; i < j; i++) {
        printf("%c", output[i]);
    }

    return 0;
}