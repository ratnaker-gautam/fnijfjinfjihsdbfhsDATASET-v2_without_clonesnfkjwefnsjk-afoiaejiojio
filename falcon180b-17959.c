//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: excited
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LENGTH 1000

int is_valid_hex_digit(char c) {
    if (isdigit(c)) {
        return 1;
    }
    if (c >= 'A' && c <= 'F') {
        return 1;
    }
    if (c >= 'a' && c <= 'f') {
        return 1;
    }
    return 0;
}

int is_valid_input(char* input) {
    int i = 0;
    while (i < strlen(input)) {
        if (!is_valid_hex_digit(input[i])) {
            return 0;
        }
        i++;
    }
    return 1;
}

unsigned char calculate_checksum(char* input) {
    int i = 0;
    int sum = 0;
    while (i < strlen(input)) {
        if (isdigit(input[i])) {
            sum += input[i] - '0';
        } else if (isalpha(input[i])) {
            sum += input[i] - 'A' + 10;
        }
        i++;
    }
    return (unsigned char) ((sum % 16) + 16) % 16;
}

int main() {
    char input[MAX_LENGTH];
    printf("Enter a hexadecimal string: ");
    fgets(input, MAX_LENGTH, stdin);
    if (!is_valid_input(input)) {
        printf("Invalid input!\n");
        return 1;
    }
    unsigned char checksum = calculate_checksum(input);
    printf("Checksum: %X\n", checksum);
    return 0;
}