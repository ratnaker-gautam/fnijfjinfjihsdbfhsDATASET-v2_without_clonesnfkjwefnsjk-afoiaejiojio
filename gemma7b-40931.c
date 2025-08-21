//Gemma-7B DATASET v1.0 Category: Hexadecimal Converter ; Style: shocked
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int num, i, j, k, l;
    char str[100], bin[100], oct[100], hex[100];

    printf("Enter a number: ");
    scanf("%d", &num);

    sprintf(str, "%x", num);

    i = 0;
    j = 0;
    k = 0;
    l = strlen(str) - 1;

    for (i = l; i >= 0; i--)
    {
        hex[j] = str[i] & 0xf0;
        bin[k] = str[i] & 0x0f;
        oct[l] = (str[i] & 0x0f) << 2;
        j++;
        k++;
        l--;
    }

    printf("Hexadecimal: ");
    for (i = 0; i < strlen(hex); i++)
    {
        printf("%x ", hex[i]);
    }

    printf("\nBinary: ");
    for (i = 0; i < strlen(bin); i++)
    {
        printf("%d ", bin[i]);
    }

    printf("\nOctal: ");
    for (i = 0; i < strlen(oct); i++)
    {
        printf("%o ", oct[i]);
    }

    printf("\n");

    return 0;
}