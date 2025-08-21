//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_INPUT_LENGTH 100

int main()
{
    char input[MAX_INPUT_LENGTH];
    char binary[MAX_INPUT_LENGTH * 8 + 1];
    int i, j;
    int input_length;
    int binary_length;

    printf("Enter a decimal number: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);
    input_length = strlen(input);

    if (input_length == 0 || input[0] == '\n')
    {
        printf("Invalid input.\n");
        return 1;
    }

    for (i = 0; i < input_length; i++)
    {
        if (!isdigit(input[i]))
        {
            printf("Invalid input.\n");
            return 1;
        }
    }

    binary_length = input_length * 8;
    binary[binary_length] = '\0';

    for (i = 0; i < input_length; i++)
    {
        j = 0;
        while (input[i]!= '\0')
        {
            binary[j] = input[i] - '0';
            j++;
            input[i]--;
        }
    }

    printf("Binary representation: %s\n", binary);

    return 0;
}