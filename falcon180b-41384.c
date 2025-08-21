//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: inquisitive
#include<stdio.h>
#include<ctype.h>
#include<string.h>

void main()
{
    char hex[100], ch;
    int decimal = 0, i = 0, j, k = 0;
    printf("Enter a hexadecimal number: ");
    for(i=0; (ch = getchar())!= '\n'; i++)
    {
        if(isxdigit(ch))
        {
            hex[i] = ch;
        }
        else
        {
            printf("Invalid input! Please enter a valid hexadecimal number.\n");
            return 0;
        }
    }
    hex[i] = '\0';
    for(j=strlen(hex)-1, k=0; j>=0; j--, k++)
    {
        if(isdigit(hex[j]))
        {
            decimal += (hex[j] - '0') * pow(16, k);
        }
        else
        {
            switch(hex[j])
            {
                case 'A':
                case 'a':
                    decimal += 10 * pow(16, k);
                    break;
                case 'B':
                case 'b':
                    decimal += 11 * pow(16, k);
                    break;
                case 'C':
                case 'c':
                    decimal += 12 * pow(16, k);
                    break;
                case 'D':
                case 'd':
                    decimal += 13 * pow(16, k);
                    break;
                case 'E':
                case 'e':
                    decimal += 14 * pow(16, k);
                    break;
                case 'F':
                case 'f':
                    decimal += 15 * pow(16, k);
                    break;
            }
        }
    }
    printf("The decimal equivalent of %s is %d.\n", hex, decimal);
}