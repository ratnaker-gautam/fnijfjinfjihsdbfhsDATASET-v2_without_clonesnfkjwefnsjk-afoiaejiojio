//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: invasive
#include <stdio.h>
#include <string.h>

void beautify(char *str)
{
    int i = 0, j = 0, k = 0, l = 0, count = 0, flag = 0;
    char temp[1024], ch, nl = '\n';

    while (str[i] != '\0')
    {
        if (str[i] == '{' || str[i] == '}')
        {
            flag = 1;
        }
        else if (str[i] == ';')
        {
            count++;
            if (count % 3 == 0)
            {
                nl = '\n';
            }
        }
        else if (str[i] == '}' && flag)
        {
            flag = 0;
            nl = '\n';
        }
        else
        {
            temp[k] = str[i];
            k++;
        }

        i++;
    }

    temp[k] = '\0';
    strcpy(str, temp);
    str[strcspn(str, "\n")] = '\0';

    return;
}

int main()
{
    char str[] = "This is a string with braces and semicolons.\nIt has a few blocks of code, enclosed in braces.\nThe code is a bit messy, but it can be beautified.\n";

    beautify(str);

    printf("%s", str);

    return 0;
}