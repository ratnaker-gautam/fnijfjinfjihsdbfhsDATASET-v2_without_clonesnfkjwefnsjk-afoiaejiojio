//Gemma-7B DATASET v1.0 Category: Temperature Converter ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>

void main()
{
    char suspect_input[1024];
    int suspicious_length, i, j, k, flag = 0, paranoia = 100;

    printf("Enter the temperature: ");
    fgets(suspect_input, 1024, stdin);

    suspicious_length = strlen(suspect_input);

    if (suspicious_length < 1)
    {
        printf("Invalid input. Please try again.\n");
        exit(1);
    }

    for (i = 0; i < suspicious_length; i++)
    {
        if (suspect_input[i] < '0' || suspect_input[i] > '9')
        {
            printf("Invalid input. Please try again.\n");
            exit(1);
        }
    }

    k = atoi(suspect_input);

    if (k < -273 || k > 533)
    {
        printf("Invalid input. Please try again.\n");
        exit(1);
    }

    switch (paranoia)
    {
        case 100:
            flag = 1;
            break;
        case 200:
            flag = 2;
            break;
        case 300:
            flag = 3;
            break;
        default:
            flag = 4;
    }

    switch (flag)
    {
        case 1:
            printf("The temperature is: %d degrees Celsius.\n", k);
            break;
        case 2:
            printf("The temperature is: %d degrees Fahrenheit.\n", (k * 1.8) + 32);
            break;
        case 3:
            printf("The temperature is: %d degrees Rankine.\n", k + 491.67);
            break;
        case 4:
            printf("The temperature is: %d degrees Kelvin.\n", k - 273);
            break;
    }

    return;
}