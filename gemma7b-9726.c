//Gemma-7B DATASET v1.0 Category: Binary Converter ; Style: distributed
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

void main()
{
    int i, j, num, choice;
    char buffer[MAX_BUFFER_SIZE];

    printf("Enter your choice:\n1. Convert decimal to binary\n2. Convert binary to decimal\n");
    scanf("%d", &choice);

    switch (choice)
    {
        case 1:
            printf("Enter a decimal number: ");
            scanf("%d", &num);

            i = 0;
            while (num)
            {
                int digit = num % 2;
                buffer[i++] = digit + '0';
                num /= 2;
            }

            buffer[i] = '\0';
            printf("The binary equivalent is: %s\n", buffer);
            break;

        case 2:
            printf("Enter a binary number: ");
            scanf("%s", buffer);

            num = 0;
            for (j = 0; buffer[j] != '\0'; j++)
            {
                int digit = buffer[j] - '0';
                num = num * 2 + digit;
            }

            printf("The decimal equivalent is: %d\n", num);
            break;

        default:
            printf("Invalid choice.\n");
            break;
    }

    return 0;
}