//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000 // maximum length of input line

int main() {
    char input_buffer[MAX_LINE_LENGTH]; // buffer to store input line
    char *token; // pointer to tokenize input line
    int decimal_number = 0; // decimal number to convert to binary
    int binary_number[33]; // binary number array to store converted binary number
    int i = 0; // index to traverse binary number array

    // prompt user to enter decimal number
    printf("Enter a decimal number: ");

    // read input line from user
    fgets(input_buffer, MAX_LINE_LENGTH, stdin);

    // remove newline character from input buffer
    input_buffer[strcspn(input_buffer, "\n")] = '\0';

    // tokenize input line
    token = strtok(input_buffer, " ");

    // convert decimal number to binary
    while (token!= NULL) {
        if (isdigit(token[0])) {
            decimal_number = atoi(token);
            break;
        } else {
            printf("Invalid input. Please enter a decimal number.\n");
            return 1;
        }
    }

    // convert decimal number to binary
    while (decimal_number > 0) {
        binary_number[i] = decimal_number % 2;
        decimal_number /= 2;
        i++;
    }

    // print binary number
    printf("Binary number: ");
    for (int j = i - 1; j >= 0; j--) {
        printf("%d", binary_number[j]);
    }

    return 0;
}