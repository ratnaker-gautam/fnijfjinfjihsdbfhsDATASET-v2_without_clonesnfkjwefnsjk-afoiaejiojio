//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a hexadecimal string
#define MAX_HEX_LENGTH 1000

int main() {
    char hex[MAX_HEX_LENGTH];
    char decimal[MAX_HEX_LENGTH];
    char input[MAX_HEX_LENGTH];

    // Prompt the user to enter a hexadecimal string
    printf("Enter a hexadecimal string: ");
    fgets(input, MAX_HEX_LENGTH, stdin);

    // Remove the newline character at the end of the input string
    input[strcspn(input, "\n")] = '\0';

    // Convert the hexadecimal string to decimal
    int i = 0;
    int j = 0;
    while (input[i]) {
        if (input[i] >= '0' && input[i] <= '9') {
            decimal[j] = input[i];
            j++;
        } else if (input[i] >= 'A' && input[i] <= 'F') {
            decimal[j] = input[i] - 'A' + 10;
            j++;
        } else if (input[i] >= 'a' && input[i] <= 'f') {
            decimal[j] = input[i] - 'a' + 10;
            j++;
        } else {
            printf("Invalid input\n");
            return 1;
        }
        i++;
    }

    // Convert the decimal string to hexadecimal
    i = 0;
    while (decimal[i]) {
        if (decimal[i] >= 0 && decimal[i] <= 9) {
            hex[i] = decimal[i] + '0';
        } else {
            hex[i] = decimal[i] - 10 + 'A';
        }
        i++;
    }

    // Display the result
    printf("Hexadecimal: %s\n", hex);

    return 0;
}