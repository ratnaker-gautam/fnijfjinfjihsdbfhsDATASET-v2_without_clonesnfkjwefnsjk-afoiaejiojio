//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LINE_LENGTH 80
#define MAX_NUM_LENGTH 16

int main() {
    char input_line[MAX_LINE_LENGTH];
    char *token;
    char hex_str[MAX_NUM_LENGTH];
    int decimal_num, i = 0, j = 0;

    printf("Enter a hexadecimal number: ");
    fgets(input_line, MAX_LINE_LENGTH, stdin);

    token = strtok(input_line, " ");
    while (token!= NULL) {
        if (strlen(token) > MAX_NUM_LENGTH) {
            printf("Error: Invalid hexadecimal number.\n");
            exit(1);
        }

        for (i = 0; i < strlen(token); i++) {
            if (!isxdigit(token[i])) {
                printf("Error: Invalid hexadecimal number.\n");
                exit(1);
            }
        }

        strcpy(hex_str, token);
        decimal_num = 0;
        for (j = strlen(hex_str) - 1; j >= 0; j--) {
            if (hex_str[j] >= 'A' && hex_str[j] <= 'F') {
                decimal_num += (int)hex_str[j] - 55;
            } else if (hex_str[j] >= 'a' && hex_str[j] <= 'f') {
                decimal_num += (int)hex_str[j] - 87;
            } else if (hex_str[j] >= '0' && hex_str[j] <= '9') {
                decimal_num += (int)hex_str[j] - 48;
            }
        }

        printf("Hexadecimal number: %s\n", token);
        printf("Decimal number: %d\n\n", decimal_num);
        token = strtok(NULL, " ");
    }

    return 0;
}