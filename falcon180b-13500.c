//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100
#define MAX_NUM_LENGTH 32

void print_binary(int num)
{
    char binary[MAX_NUM_LENGTH];
    int i = 0;
    while (num > 0)
    {
        if (num % 2 == 1)
        {
            binary[i] = '1';
        }
        else
        {
            binary[i] = '0';
        }
        i++;
        num /= 2;
    }
    printf("%s\n", binary);
}

int main()
{
    char input[MAX_LENGTH];
    char binary_output[MAX_NUM_LENGTH];

    printf("Enter a number to convert to binary: ");
    fgets(input, MAX_LENGTH, stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Check if input is a valid number
    for (int i = 0; i < strlen(input); i++)
    {
        if (!isdigit(input[i]))
        {
            printf("Invalid input. Please enter a valid number.\n");
            return 1;
        }
    }

    // Convert input to binary
    int num = atoi(input);
    sprintf(binary_output, "%b", num);

    printf("Binary equivalent: ");
    print_binary(num);

    return 0;
}