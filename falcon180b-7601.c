//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

int main() {
    char input[MAX_SIZE];
    int decimal;
    int binary[MAX_SIZE];
    int i, j, size;

    printf("Enter a decimal number: ");
    fgets(input, MAX_SIZE, stdin);

    // Remove newline character
    input[strcspn(input, "\n")] = '\0';

    decimal = atoi(input);

    if (decimal == 0) {
        printf("Binary representation: 0\n");
        return 0;
    }

    i = 0;
    while (decimal > 0) {
        binary[i] = decimal % 2;
        decimal /= 2;
        i++;
    }

    size = i;

    // Reverse the binary array
    for (j = 0; j < size / 2; j++) {
        int temp = binary[j];
        binary[j] = binary[size - j - 1];
        binary[size - j - 1] = temp;
    }

    printf("Binary representation: ");

    for (j = size - 1; j >= 0; j--) {
        printf("%d", binary[j]);
    }

    printf("\n");

    return 0;
}