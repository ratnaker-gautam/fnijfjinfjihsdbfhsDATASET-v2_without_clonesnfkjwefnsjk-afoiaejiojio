//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 1000

int main()
{
    char input[MAX_SIZE];
    char output[MAX_SIZE];
    int i, j;
    int len;

    printf("Enter a hexadecimal number: ");
    fgets(input, MAX_SIZE, stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Check if input is a valid hexadecimal number
    for (i = 0; i < strlen(input); i++)
    {
        if (!isxdigit(input[i]))
        {
            printf("Error: Invalid hexadecimal number\n");
            return 1;
        }
    }

    // Convert hexadecimal to decimal
    len = strlen(input);
    for (i = 0, j = 0; i < len; i++)
    {
        if (isdigit(input[i]))
        {
            output[j++] = input[i];
        }
        else if (isupper(input[i]))
        {
            output[j++] = input[i] - 'A' + 10;
        }
        else
        {
            output[j++] = input[i] - 'a' + 10;
        }
    }

    // Print output
    printf("Decimal equivalent: %s\n", output);

    return 0;
}