//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the maximum length of the binary string
#define MAX_BIN_LEN 32

// Function to convert decimal to binary
void dec_to_bin(int dec, char *bin) {
    int i = 0;
    while (dec!= 0) {
        bin[i++] = dec % 2 + '0';
        dec /= 2;
    }
    bin[i] = '\0'; // Add null terminator
    reverse(bin); // Reverse the binary string
}

// Function to reverse a string
void reverse(char *str) {
    int len = strlen(str);
    char temp;
    for (int i = 0; i < len / 2; i++) {
        temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

// Function to validate input
int validate_input(char *input) {
    int len = strlen(input);
    if (len == 0) {
        printf("Error: Empty input.\n");
        return 0;
    }
    for (int i = 0; i < len; i++) {
        if (!isdigit(input[i])) {
            printf("Error: Invalid input.\n");
            return 0;
        }
    }
    return 1;
}

int main(int argc, char **argv) {
    if (argc!= 2) {
        printf("Usage: %s <decimal_number>\n", argv[0]);
        return 1;
    }
    char input[MAX_BIN_LEN];
    strcpy(input, argv[1]); // Copy input to buffer
    if (!validate_input(input)) {
        return 1;
    }
    int dec = atoi(input); // Convert input to decimal
    char bin[MAX_BIN_LEN];
    dec_to_bin(dec, bin); // Convert decimal to binary
    printf("Binary: %s\n", bin);
    return 0;
}