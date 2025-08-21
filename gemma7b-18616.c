//Gemma-7B DATASET v1.0 Category: Binary Converter ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int num, i, choice, octal, binary, decimal;
    char binary_str[20], octal_str[20];

    printf("Enter 1 for Binary to Decimal, 2 for Decimal to Binary, 3 for Octal to Decimal:\n");
    scanf("%d", &choice);

    switch (choice)
    {
        case 1:
            printf("Enter the binary number: ");
            scanf("%d", &num);

            binary_str[0] = num % 2;
            for (i = 1; num / 2 >= 0; i++)
            {
                binary_str[i] = (num / 2) % 2;
                num /= 2;
            }

            printf("The decimal equivalent is: ");
            printf("%d", binary_str[0] + 2 * (binary_str[1] - '0') + 2 * (binary_str[2] - '0') * pow(2, binary_str[1]));

            break;

        case 2:
            printf("Enter the decimal number: ");
            scanf("%d", &num);

            decimal = num;
            i = 0;
            binary_str[i] = decimal % 2;
            decimal /= 2;
            while (decimal)
            {
                binary_str[++i] = decimal % 2;
                decimal /= 2;
            }

            printf("The binary equivalent is: ");
            for (i = binary_str[0] - 1; i >= 0; i--)
            {
                printf("%d ", binary_str[i]);
            }

            break;

        case 3:
            printf("Enter the octal number: ");
            scanf("%d", &num);

            octal_str[0] = num % 8;
            for (i = 1; num / 8 >= 0; i++)
            {
                octal_str[i] = (num / 8) % 8;
                num /= 8;
            }

            printf("The decimal equivalent is: ");
            printf("%d", octal_str[0] + 8 * (octal_str[1] - '0') + 8 * (octal_str[2] - '0') * pow(8, octal_str[1]));

            break;
    }

    return 0;
}