//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char *str1 = "This is a string to be beautified.";
    char *str2 = "This string has a lot of punctuation marks!!!";
    char *str3 = "This string has a mix of upper and lower case letters.";

    printf("Original string: \n");
    printf("%s\n", str1);

    printf("Beautified string: \n");
    beautify(str1);
    printf("%s\n", str1);

    printf("Original string: \n");
    printf("%s\n", str2);

    printf("Beautified string: \n");
    beautify(str2);
    printf("%s\n", str2);

    printf("Original string: \n");
    printf("%s\n", str3);

    printf("Beautified string: \n");
    beautify(str3);
    printf("%s\n", str3);

    return 0;
}

void beautify(char *str)
{
    char *p = str;
    int i = 0;
    int flag = 0;

    while (*p)
    {
        if ((*p >= 'a' && *p <= 'z') || (*p >= 'A' && *p <= 'Z'))
        {
            flag = 1;
        }
        else if (flag && (*p == ',' || *p == '.' || *p == '!'))
        {
            p++;
            while (*p && !((*p >= 'a' && *p <= 'z') || (*p >= 'A' && *p <= 'Z')))
            {
                *p = ' ';
                p++;
            }
            flag = 0;
        }
        p++;
    }

    return;
}