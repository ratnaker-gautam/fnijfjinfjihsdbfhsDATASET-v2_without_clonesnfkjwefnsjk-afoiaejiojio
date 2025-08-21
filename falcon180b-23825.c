//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int main()
{
    char input[100];
    int i = 0;
    printf("Enter a hexadecimal number: ");
    fgets(input, sizeof(input), stdin);

    for (i = 0; i < strlen(input); i++)
    {
        if (!isxdigit(input[i]))
        {
            printf("Invalid input. Please enter a valid hexadecimal number.\n");
            exit(1);
        }
    }

    printf("Hexadecimal number: %s\n", input);
    printf("Decimal number: ");

    int decimal = 0;
    int power = 0;
    for (i = strlen(input) - 1; i >= 0; i--)
    {
        if (isdigit(input[i]))
        {
            decimal += (input[i] - '0') * pow(16, power);
        }
        else if (isalpha(input[i]))
        {
            if (isupper(input[i]))
            {
                decimal += (input[i] - 'A' + 10) * pow(16, power);
            }
            else
            {
                decimal += (input[i] - 'a' + 10) * pow(16, power);
            }
        }
        power++;
    }

    printf("%d\n", decimal);

    return 0;
}