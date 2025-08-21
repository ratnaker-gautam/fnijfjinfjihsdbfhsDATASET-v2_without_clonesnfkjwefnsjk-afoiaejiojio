//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: minimalist
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1000

int is_valid_hex(char c) {
    return (c >= '0' && c <= '9') || (c >= 'A' && c <= 'F') || (c >= 'a' && c <= 'f');
}

int is_valid_input(char *input) {
    int i;
    for (i = 0; i < strlen(input); i++) {
        if (!is_valid_hex(input[i])) {
            return 0;
        }
    }
    return 1;
}

int hex_to_int(char c) {
    if (c >= '0' && c <= '9') {
        return c - '0';
    } else if (c >= 'A' && c <= 'F') {
        return c - 'A' + 10;
    } else if (c >= 'a' && c <= 'f') {
        return c - 'a' + 10;
    } else {
        return -1;
    }
}

int calculate_checksum(char *input) {
    int sum = 0;
    int i;
    for (i = 0; i < strlen(input); i += 2) {
        sum += hex_to_int(input[i]) * 16 + hex_to_int(input[i + 1]);
    }
    return sum;
}

int main(int argc, char *argv[]) {
    char input[MAX_LINE_SIZE];
    printf("Enter a hexadecimal string: ");
    fgets(input, MAX_LINE_SIZE, stdin);
    input[strcspn(input, "\n")] = '\0'; // remove newline character
    if (is_valid_input(input)) {
        int checksum = calculate_checksum(input);
        printf("The checksum is: %d\n", checksum);
    } else {
        printf("Invalid input\n");
    }
    return 0;
}