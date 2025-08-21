//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_INPUT_SIZE 64
#define TRUE 1
#define FALSE 0

int is_valid_hex(char c);
int is_valid_input(char* input);

int main(int argc, char* argv[]) {
    char input[MAX_INPUT_SIZE];
    int hex_value;
    int decimal_value;
    char hex_output[MAX_INPUT_SIZE];
    
    printf("Welcome to the C Hexadecimal Converter!\n");
    printf("Please enter a hexadecimal value to convert to decimal:\n");
    fgets(input, MAX_INPUT_SIZE, stdin);
    
    if (!is_valid_input(input)) {
        printf("Error: Invalid input.\n");
        return 1;
    }
    
    for (int i = 0; i < strlen(input); i++) {
        if (!is_valid_hex(input[i])) {
            printf("Error: Invalid hexadecimal value.\n");
            return 1;
        }
    }
    
    hex_value = strtol(input, NULL, 16);
    decimal_value = hex_value;
    
    sprintf(hex_output, "The decimal value of %s is %d.\n", input, decimal_value);
    printf("%s", hex_output);
    
    return 0;
}

int is_valid_hex(char c) {
    if ((c >= '0' && c <= '9') || (c >= 'A' && c <= 'F') || (c >= 'a' && c <= 'f')) {
        return TRUE;
    } else {
        return FALSE;
    }
}

int is_valid_input(char* input) {
    for (int i = 0; i < strlen(input); i++) {
        if (!is_valid_hex(input[i])) {
            return FALSE;
        }
    }
    return TRUE;
}