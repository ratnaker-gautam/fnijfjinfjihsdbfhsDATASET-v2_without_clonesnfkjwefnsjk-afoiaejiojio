//Gemma-7B DATASET v1.0 Category: Binary Converter ; Style: real-life
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int num, choice, binary[100], i = 0;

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

            while (num)
            {
                int digit = num % 2;
                binary[i++] = digit;
                num /= 2;
            }

            printf("Your binary number is: ");
            for (i = binary[0]; i < i; i--)
            {
                printf("%d ", binary[i]);
            }
            break;

        case 2:
            printf("Enter a binary number: ");
            scanf("%d", &num);

            i = 0;
            while (num)
            {
                int digit = num % 2;
                binary[i++] = digit;
                num /= 2;
            }

            printf("Your decimal number is: ");
            for (i = binary[0]; i < i; i--)
            {
                printf("%d ", binary[i]);
            }
            break;

        default:
            printf("Invalid choice.\n");
    }

    return 0;
}