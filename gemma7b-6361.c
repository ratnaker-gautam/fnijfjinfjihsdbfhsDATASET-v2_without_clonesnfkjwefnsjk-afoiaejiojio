//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char str[1024] = "";
    char str_sanitized[1024] = "";
    int i = 0;
    int flag = 0;

    printf("Enter a string: ");
    fgets(str, 1024, stdin);

    for (i = 0; str[i] != '\0'; i++)
    {
        if (str[i] >= 'a' && str[i] <= 'z')
        {
            str_sanitized[i] = str[i] - 32;
        }
        else if (str[i] >= 'A' && str[i] <= 'Z')
        {
            str_sanitized[i] = str[i] + 32;
        }
        else if (str[i] >= '0' && str[i] <= '9')
        {
            str_sanitized[i] = str[i];
        }
        else if (str[i] == ' ' || str[i] == '\n' || str[i] == '\t')
        {
            str_sanitized[i] = ' ';
        }
        else
        {
            flag = 1;
            break;
        }
    }

    if (flag == 0)
    {
        printf("Sanitized string: %s\n", str_sanitized);
    }
    else
    {
        printf("Error: Invalid input.\n");
    }

    return 0;
}