//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>

// Define the number of bits in a byte
#define BITS_PER_BYTE 8

// Define the maximum number of bits that can be used in the program
#define MAX_BITS 64

int main() {
    int numBits;
    int choice;
    char input[MAX_BITS + 1];
    int i;

    // Get the number of bits from the user
    printf("How many bits would you like to use? (1-64)\n");
    scanf("%d", &numBits);

    // Check if the number of bits is valid
    if (numBits < 1 || numBits > MAX_BITS) {
        printf("Invalid number of bits!\n");
        return 1;
    }

    // Get the binary input from the user
    printf("Enter a binary number (up to %d bits):\n", numBits);
    fgets(input, MAX_BITS + 1, stdin);

    // Remove the newline character from the input
    input[strcspn(input, "\n")] = '\0';

    // Check if the input is valid
    if (strlen(input)!= numBits) {
        printf("Invalid binary number!\n");
        return 1;
    }

    // Convert the binary input to an integer
    int num = 0;
    for (i = 0; i < numBits; i++) {
        if (input[i] == '1') {
            num += pow(2, numBits - i - 1);
        }
    }

    // Perform bitwise operations on the integer
    printf("Enter the operation you would like to perform:\n");
    printf("1. AND\n");
    printf("2. OR\n");
    printf("3. XOR\n");
    printf("4. NOT\n");
    scanf("%d", &choice);

    // Perform the selected operation
    switch (choice) {
        case 1: // AND
            printf("Enter the second number:\n");
            scanf("%d", &numBits);
            printf("Result: %d\n", num & (int)pow(2, numBits - 1));
            break;
        case 2: // OR
            printf("Enter the second number:\n");
            scanf("%d", &numBits);
            printf("Result: %d\n", num | (int)pow(2, numBits - 1));
            break;
        case 3: // XOR
            printf("Enter the second number:\n");
            scanf("%d", &numBits);
            printf("Result: %d\n", num ^ (int)pow(2, numBits - 1));
            break;
        case 4: // NOT
            printf("Result: %d\n", ~num);
            break;
        default:
            printf("Invalid operation!\n");
    }

    return 0;
}