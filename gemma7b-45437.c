//Gemma-7B DATASET v1.0 Category: Binary Converter ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int num, choice, decimal, binary[10], i = 0;

    printf("Welcome to the Binary Converter!\n");
    printf("Please choose an option:\n");
    printf("1. Convert decimal to binary\n");
    printf("2. Convert binary to decimal\n");

    scanf("%d", &choice);

    switch (choice)
    {
        case 1:
            printf("Enter a decimal number: ");
            scanf("%d", &num);
            decimal = num;
            while (decimal)
            {
                binary[i++] = decimal % 2;
                decimal /= 2;
            }
            printf("Your binary number is: ");
            for (i = i - 1; i >= 0; i--)
            {
                printf("%d ", binary[i]);
            }
            break;

        case 2:
            printf("Enter a binary number: ");
            scanf("%d", &num);
            binary[0] = num % 2;
            num /= 2;
            while (num)
            {
                binary[i++] = num % 2;
                num /= 2;
            }
            printf("Your decimal number is: ");
            for (i = i - 1; i >= 0; i--)
            {
                printf("%d ", binary[i]);
            }
            break;

        default:
            printf("Invalid choice.\n");
    }

    return 0;
}