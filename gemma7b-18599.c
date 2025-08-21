//Gemma-7B DATASET v1.0 Category: Error handling ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    int i = 0, j = 0, k = 0, err_code = 0;
    char *str1 = NULL, *str2 = NULL, *str3 = NULL;

    str1 = malloc(10);
    if (str1 == NULL)
    {
        err_code = 1;
        goto ERROR;
    }

    str2 = malloc(20);
    if (str2 == NULL)
    {
        err_code = 2;
        goto ERROR;
    }

    str3 = malloc(30);
    if (str3 == NULL)
    {
        err_code = 3;
        goto ERROR;
    }

    for (i = 0; i < 10; i++)
    {
        for (j = 0; j < 20; j++)
        {
            for (k = 0; k < 30; k++)
            {
                str1[i] = str2[j] = str3[k] = 'a' + i + j + k;
            }
        }
    }

ERROR:
    if (err_code)
    {
        printf("Error occurred: Code %d\n", err_code);
    }
    else
    {
        printf("Operation successful!\n");
    }

    free(str1);
    free(str2);
    free(str3);

    return 0;
}