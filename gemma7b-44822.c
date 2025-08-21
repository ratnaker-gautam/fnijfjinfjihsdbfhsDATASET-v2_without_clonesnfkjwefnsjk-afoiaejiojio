//Gemma-7B DATASET v1.0 Category: Hexadecimal Converter ; Style: retro
#include <stdio.h>
#include <stdlib.h>

void main()
{
    char input[10];
    int i, num, hex_val;
    unsigned char hex_char;

    printf("Enter a hexadecimal number: ");
    scanf("%s", input);

    for (i = 0; input[i] != '\0'; i++)
    {
        if (input[i] >= 'a' && input[i] <= 'f')
        {
            hex_val = input[i] - 'a' + 10;
        }
        else if (input[i] >= 'A' && input[i] <= 'F')
        {
            hex_val = input[i] - 'A' + 10;
        }
        else if (input[i] >= '0' && input[i] <= '9')
        {
            hex_val = input[i] - '0';
        }
        else
        {
            printf("Invalid input.\n");
            exit(1);
        }

        num = num * 16 + hex_val;
    }

    printf("Hexadecimal equivalent: ");
    for (i = 0; num > 0; i++)
    {
        hex_char = num % 16;
        num /= 16;
        if (hex_char < 10)
        {
            printf("%d ", hex_char);
        }
        else
        {
            printf("%c ", hex_char + 55);
        }
    }

    printf("\n");

    return 0;
}