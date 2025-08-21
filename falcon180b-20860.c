//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

int is_valid_hex_digit(char c) {
    return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F');
}

int is_valid_checksum(char *checksum) {
    int i;
    for (i = 0; i < strlen(checksum); i++) {
        if (!is_valid_hex_digit(checksum[i])) {
            return 0;
        }
    }
    return 1;
}

int calculate_checksum(char *line) {
    int i, sum = 0;
    for (i = 0; i < strlen(line); i++) {
        if (is_valid_hex_digit(line[i])) {
            sum += (line[i] - '0');
        } else {
            sum += (line[i] - 'A' + 10);
        }
    }
    return sum % 16;
}

int main() {
    char line[MAX_LINE_LENGTH];
    char checksum[3];
    printf("Enter a line of hex data: ");
    fgets(line, MAX_LINE_LENGTH, stdin);
    printf("Enter the checksum: ");
    fgets(checksum, 3, stdin);
    if (is_valid_checksum(checksum)) {
        int calculated_checksum = calculate_checksum(line);
        if (calculated_checksum == (atoi(checksum) & 0x0F)) {
            printf("Valid checksum\n");
        } else {
            printf("Invalid checksum\n");
        }
    } else {
        printf("Invalid checksum format\n");
    }
    return 0;
}