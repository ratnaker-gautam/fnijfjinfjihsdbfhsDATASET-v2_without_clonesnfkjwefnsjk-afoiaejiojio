//Gemma-7B DATASET v1.0 Category: Hexadecimal Converter ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void paranoid_hex_converter(void)
{
    char input[1024];
    char output[1024];
    int i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, y, z;

    printf("Enter a hexadecimal number: ");
    fgets(input, 1024, stdin);

    // Validate input
    if (strlen(input) > 20)
    {
        printf("Error: Input too long.\n");
        return;
    }

    // Convert input to uppercase
    for (i = 0; input[i] != '\0'; i++)
    {
        if (input[i] >= 'a')
            input[i] -= 32;
    }

    // Check for invalid characters
    for (i = 0; input[i] != '\0'; i++)
    {
        if (!((input[i] >= '0' && input[i] <= '9') || (input[i] >= 'A' && input[i] <= 'F')))
        {
            printf("Error: Invalid character.\n");
            return;
        }
    }

    // Calculate the number of digits in the input
    l = 0;
    while (input[l] != '\0')
        l++;

    // Allocate memory for the output
    memset(output, 0, l * 2);

    // Convert the input to hexadecimal
    for (i = 0; input[i] != '\0'; i++)
    {
        n = input[i] - '0';
        o = n / 16;
        p = n % 16;
        output[2 * i] = '0' + o;
        output[2 * i + 1] = '0' + p;
    }

    // Print the output
    printf("Hexadecimal conversion: ");
    for (i = 0; output[i] != '\0'; i++)
    {
        printf("%c ", output[i]);
    }
    printf("\n");
}

int main()
{
    paranoid_hex_converter();
    return 0;
}