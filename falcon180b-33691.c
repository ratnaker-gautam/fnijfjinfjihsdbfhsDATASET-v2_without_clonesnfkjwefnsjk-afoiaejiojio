//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: active
#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main()
{
    char hexadecimal[100];
    char decimal[100];
    int i = 0, j = 0, k = 0;
    int hex_to_decimal(char hex)
    {
        if(hex >= '0' && hex <= '9')
        {
            return hex - '0';
        }
        else if(hex >= 'A' && hex <= 'F')
        {
            return hex - 'A' + 10;
        }
        else if(hex >= 'a' && hex <= 'f')
        {
            return hex - 'a' + 10;
        }
    }
    int decimal_to_hexadecimal(int decimal)
    {
        if(decimal < 10)
        {
            return decimal + '0';
        }
        else
        {
            return (decimal - 10) + 'A';
        }
    }
    printf("Enter hexadecimal number: ");
    scanf("%s", hexadecimal);
    for(i = 0; hexadecimal[i]!= '\0'; i++)
    {
        if(!isxdigit(hexadecimal[i]))
        {
            printf("Invalid hexadecimal number!\n");
            return 0;
        }
    }
    for(i = strlen(hexadecimal) - 1, j = 0; i >= 0; i--, j++)
    {
        decimal[j] = hexadecimal[i];
    }
    decimal[j] = '\0';
    for(i = 0; decimal[i]!= '\0'; i++)
    {
        k = hex_to_decimal(decimal[i]);
        if(k == -1)
        {
            printf("Invalid hexadecimal number!\n");
            return 0;
        }
        printf("%d", k);
    }
    printf("\n");
    return 0;
}