//LLAMA2-13B DATASET v1.0 Category: Binary Converter ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BINARY_SIZE 32

int main() {
    int binary[BINARY_SIZE];
    int num, i;
    char str[BINARY_SIZE];

    printf("Enter a number: ");
    scanf("%d", &num);

    // Convert the number to binary
    for (i = 0; i < BINARY_SIZE; i++) {
        binary[i] = num % 2;
        num /= 2;
    }

    // Print the binary representation
    for (i = 0; i < BINARY_SIZE; i++) {
        str[i] = binary[i] + '0';
    }
    printf("Binary representation of %d: %s\n", num, str);

    // Ask the user if they want to convert another number
    printf("Do you want to convert another number? (y/n): ");
    char answer = getchar();

    if (answer == 'y') {
        // Clear the binary array and start again
        for (i = 0; i < BINARY_SIZE; i++) {
            binary[i] = 0;
        }
        printf("Enter another number: ");
        scanf("%d", &num);
        convert_binary(num);
    } else {
        printf("Goodbye!\n");
    }

    return 0;
}

void convert_binary(int num) {
    int binary[BINARY_SIZE];
    int i;

    // Convert the number to binary
    for (i = 0; i < BINARY_SIZE; i++) {
        binary[i] = num % 2;
        num /= 2;
    }

    // Print the binary representation
    for (i = 0; i < BINARY_SIZE; i++) {
        printf("%d", binary[i]);
    }
    printf("\n");
}