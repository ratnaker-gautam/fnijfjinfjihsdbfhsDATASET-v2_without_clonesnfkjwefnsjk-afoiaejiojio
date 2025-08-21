//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

int main() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH];
    char temp[MAX_LENGTH];
    int i, j, k;
    int length;
    int bit_count = 0;

    // Prompt the user to enter a binary string
    printf("Enter a binary string: ");
    fgets(input, MAX_LENGTH, stdin);

    // Remove the newline character from the input string
    input[strcspn(input, "\n")] = '\0';

    // Check if the input string is valid
    for (i = 0; i < strlen(input); i++) {
        if (!isdigit(input[i]) && input[i]!= '0' && input[i]!= '1') {
            printf("Invalid input string.\n");
            return 1;
        }
    }

    // Convert the binary string to uppercase
    for (i = 0; i < strlen(input); i++) {
        temp[i] = toupper(input[i]);
    }

    // Count the number of bits in the binary string
    for (i = 0; i < strlen(temp); i++) {
        if (temp[i] == '1') {
            bit_count++;
        }
    }

    // Convert the binary string to decimal
    k = 0;
    for (i = strlen(temp) - 1; i >= 0; i--) {
        if (temp[i] == '1') {
            output[k++] = '1';
        } else {
            output[k++] = '0';
        }
    }
    output[k] = '\0';

    // Display the decimal equivalent
    printf("Decimal equivalent: %s\n", output);

    // Display the number of bits in the binary string
    printf("Number of bits: %d\n", bit_count);

    return 0;
}