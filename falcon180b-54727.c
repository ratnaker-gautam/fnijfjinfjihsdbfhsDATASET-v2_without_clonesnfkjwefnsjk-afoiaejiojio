//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000 // Maximum size of input string

// Function to calculate the checksum of a string
unsigned int calculate_checksum(char* str) {
    unsigned int sum = 0;
    int i;
    for (i = 0; i < strlen(str); i++) {
        sum += str[i];
    }
    return sum;
}

// Function to validate the checksum of a string
int validate_checksum(char* str, unsigned int checksum) {
    unsigned int sum = calculate_checksum(str);
    if (sum == checksum) {
        return 1;
    } else {
        return 0;
    }
}

// Function to generate a checksum for a string
void generate_checksum(char* str, char* checksum_str) {
    unsigned int checksum = calculate_checksum(str);
    sprintf(checksum_str, "%04X", checksum); // Convert checksum to hexadecimal and pad with zeros
}

int main() {
    char input_str[MAX_SIZE];
    char checksum_str[MAX_SIZE];

    printf("Enter a string: ");
    fgets(input_str, MAX_SIZE, stdin); // Read input string

    generate_checksum(input_str, checksum_str); // Generate checksum for input string

    printf("Input string: %s\n", input_str);
    printf("Checksum: %s\n", checksum_str);

    if (validate_checksum(input_str, strtol(checksum_str, NULL, 16))) { // Convert checksum string back to integer and validate
        printf("Checksum is valid.\n");
    } else {
        printf("Checksum is invalid.\n");
    }

    return 0;
}