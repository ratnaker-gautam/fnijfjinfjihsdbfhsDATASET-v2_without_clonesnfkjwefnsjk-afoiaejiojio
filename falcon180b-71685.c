//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: inquisitive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000

int is_valid_hex_digit(char c) {
    return (isdigit(c) || (c >= 'A' && c <= 'F') || (c >= 'a' && c <= 'f'));
}

int is_valid_input(char *input) {
    int i;
    for (i = 0; i < strlen(input); i++) {
        if (!is_valid_hex_digit(input[i])) {
            return 0;
        }
    }
    return 1;
}

int calculate_checksum(char *input) {
    int sum = 0;
    int i;
    for (i = 0; i < strlen(input); i++) {
        if (isdigit(input[i])) {
            sum += input[i] - '0';
        } else if (isupper(input[i])) {
            sum += input[i] - 'A' + 10;
        } else {
            sum += input[i] - 'a' + 10;
        }
    }
    return sum % 16;
}

int main() {
    char input[MAX_LINE_LENGTH];
    printf("Enter a hexadecimal string: ");
    fgets(input, MAX_LINE_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0';

    if (!is_valid_input(input)) {
        printf("Invalid input. Please enter a valid hexadecimal string.\n");
        return 1;
    }

    int checksum = calculate_checksum(input);
    printf("The checksum of %s is %d.\n", input, checksum);

    return 0;
}