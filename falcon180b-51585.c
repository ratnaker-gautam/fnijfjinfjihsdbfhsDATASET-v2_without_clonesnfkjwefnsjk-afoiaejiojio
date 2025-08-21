//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NUM_LENGTH 100

int main() {
    char binary_num[MAX_NUM_LENGTH];
    char decimal_num[MAX_NUM_LENGTH];
    char hexadecimal_num[MAX_NUM_LENGTH];
    char input_num[MAX_NUM_LENGTH];
    int num_len;
    int i;
    int j;
    int k;
    int decimal_value;
    int hexadecimal_value;
    int binary_value;
    int valid_input = 0;

    // Prompt user for input
    printf("Enter a number to convert:\n");
    fgets(input_num, MAX_NUM_LENGTH, stdin);

    // Remove newline character from input
    input_num[strcspn(input_num, "\n")] = '\0';

    // Check if input is valid
    if (strlen(input_num) == 0 || strspn(input_num, "0123456789")!= strlen(input_num)) {
        printf("Invalid input!\n");
        return 0;
    }

    // Convert input to decimal
    decimal_value = atoi(input_num);

    // Convert decimal to binary
    sprintf(binary_num, "%b", decimal_value);

    // Convert decimal to hexadecimal
    sprintf(hexadecimal_num, "%x", decimal_value);

    // Calculate length of binary and hexadecimal numbers
    num_len = strlen(binary_num);
    num_len = strlen(hexadecimal_num);

    // Add leading zeros to binary and hexadecimal numbers
    for (i = num_len; i < MAX_NUM_LENGTH; i++) {
        strcat(binary_num, "0");
        strcat(hexadecimal_num, "0");
    }

    // Print results
    printf("The binary representation of %s is %s.\n", input_num, binary_num);
    printf("The hexadecimal representation of %s is %s.\n", input_num, hexadecimal_num);

    return 0;
}