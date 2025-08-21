//Gemma-7B DATASET v1.0 Category: Color Code Converter ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void color_code_converter(char **str)
{
    char *p = *str;
    char r, g, b, a;
    int i = 0;

    while (*p)
    {
        if (*p == 'r')
        {
            r = atoi(p + 1);
            i++;
        }
        else if (*p == 'g')
        {
            g = atoi(p + 1);
            i++;
        }
        else if (*p == 'b')
        {
            b = atoi(p + 1);
            i++;
        }
        else if (*p == 'a')
        {
            a = atoi(p + 1);
            i++;
        }
        else if (*p == ')')
        {
            if (i == 4)
            {
                printf("RGB (%d, %d, %d, %d)\n", r, g, b, a);
            }
            i = 0;
        }
        p++;
    }
}

int main()
{
    char str[] = "rgb(255, 255, 255), rgba(255, 255, 255, 100)";
    color_code_converter(&str);

    return 0;
}