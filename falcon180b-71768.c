//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 100
#define MAX_OUTPUT_SIZE 1000

int main() {
    char input[MAX_INPUT_SIZE];
    char output[MAX_OUTPUT_SIZE];
    int input_size, i;

    // Get input from user
    printf("Enter a binary number: ");
    fgets(input, MAX_INPUT_SIZE, stdin);
    input_size = strlen(input);

    // Convert binary to decimal
    int decimal = 0;
    for (i = 0; i < input_size; i++) {
        if (input[i] == '1') {
            decimal += pow(2, input_size - i - 1);
        }
    }

    // Convert decimal to binary
    char binary[MAX_OUTPUT_SIZE];
    int j = 0;
    while (decimal > 0) {
        if (decimal % 2 == 0) {
            strcat(binary, "0");
        } else {
            strcat(binary, "1");
        }
        decimal /= 2;
        j++;
    }

    // Reverse the binary string
    for (i = 0; i < j / 2; i++) {
        char temp = binary[i];
        binary[i] = binary[j - i - 1];
        binary[j - i - 1] = temp;
    }

    // Print the result
    printf("The decimal equivalent of %s is %s\n", input, binary);

    return 0;
}