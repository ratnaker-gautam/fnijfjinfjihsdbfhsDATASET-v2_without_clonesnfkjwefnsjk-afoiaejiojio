//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: brave
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LENGTH 1000

int is_valid_input(char* input) {
    int i;
    for (i = 0; i < strlen(input); i++) {
        if (!isdigit(input[i])) {
            return 0;
        }
    }
    return 1;
}

void generate_random_string(char* output, int length) {
    int i;
    for (i = 0; i < length; i++) {
        output[i] = '0' + rand() % 10;
    }
    output[length] = '\0';
}

int calculate_checksum(char* input) {
    int sum = 0;
    int i;
    for (i = 0; i < strlen(input); i++) {
        sum += input[i] - '0';
    }
    return sum % 10;
}

int main() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH];
    int length;

    printf("Enter a string of digits (up to %d characters): ", MAX_LENGTH - 1);
    fgets(input, MAX_LENGTH, stdin);

    if (!is_valid_input(input)) {
        printf("Invalid input. Please enter a string of digits only.\n");
        return 1;
    }

    length = strlen(input);

    generate_random_string(output, length);

    int checksum = calculate_checksum(input);

    printf("Input string: %s\n", input);
    printf("Checksum: %d\n", checksum);
    printf("Output string with checksum: %s\n", output);

    return 0;
}