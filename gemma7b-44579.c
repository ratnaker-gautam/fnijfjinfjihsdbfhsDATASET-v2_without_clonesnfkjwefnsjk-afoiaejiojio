//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char input[256];
    int input_length = 0;
    int converted_number = 0;
    int flag = 0;

    printf("Enter a number (in any format): ");
    fgets(input, 256, stdin);

    input_length = strlen(input);

    if (input_length > 0)
    {
        for (int i = 0; i < input_length; i++)
        {
            if (input[i] >= 'a' && input[i] <= 'z')
            {
                flag = 1;
            }
        }
    }

    if (flag == 1)
    {
        printf("Error: Invalid input format. Please use only numbers.\n");
    }
    else
    {
        converted_number = atoi(input);

        switch (converted_number)
        {
            case 0:
                printf("Converted number: 0\n");
                break;
            case 1:
                printf("Converted number: 1\n");
                break;
            case 2:
                printf("Converted number: 2\n");
                break;
            case 3:
                printf("Converted number: 3\n");
                break;
            default:
                printf("Error: Invalid number. Please enter a number between 0 and 3.\n");
                break;
        }
    }

    return 0;
}