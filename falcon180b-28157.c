//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 1000

int is_hex(char c) {
    if (c >= '0' && c <= '9')
        return 1;
    if (c >= 'A' && c <= 'F')
        return 1;
    if (c >= 'a' && c <= 'f')
        return 1;
    return 0;
}

int main() {
    char input[MAX_LEN];
    char *output;
    int i, j;
    int len;
    printf("Enter a hexadecimal number: ");
    fgets(input, MAX_LEN, stdin);
    len = strlen(input);
    if (len == 0) {
        printf("Error: empty input\n");
        return 1;
    }
    for (i = 0; i < len; i++) {
        if (!is_hex(input[i])) {
            printf("Error: invalid hexadecimal character\n");
            return 1;
        }
    }
    output = malloc(len * 2 + 1);
    if (output == NULL) {
        printf("Error: out of memory\n");
        return 1;
    }
    for (i = 0, j = 0; i < len; i++) {
        if (input[i] >= '0' && input[i] <= '9') {
            output[j++] = input[i];
        } else if (input[i] >= 'A' && input[i] <= 'F') {
            output[j++] = input[i] - 'A' + 10;
        } else if (input[i] >= 'a' && input[i] <= 'f') {
            output[j++] = input[i] - 'a' + 10;
        }
    }
    output[j] = '\0';
    printf("Hexadecimal: %s\n", output);
    free(output);
    return 0;
}