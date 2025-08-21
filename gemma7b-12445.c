//Gemma-7B DATASET v1.0 Category: Hexadecimal Converter ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void convert_hex(char *hex_string)
{
    char *p = hex_string;
    int i = 0;
    int num = 0;

    while (*p)
    {
        if (*p >= 'a' && *p <= 'f')
        {
            num = num * 16 + *p - 'a' + 10;
        }
        else if (*p >= 'A' && *p <= 'F')
        {
            num = num * 16 + *p - 'A' + 10;
        }
        else if (*p >= '0' && *p <= '9')
        {
            num = num * 16 + *p - '0';
        }
        else
        {
            break;
        }

        p++;
        i++;
    }

    if (i == 0)
    {
        printf("Error: Invalid hexadecimal string.\n");
    }
    else
    {
        printf("Converted hexadecimal string: %x\n", num);
    }
}

int main()
{
    char hex_string[20] = "12AB";
    convert_hex(hex_string);

    return 0;
}