//Gemma-7B DATASET v1.0 Category: Error handling ; Style: random
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int err_no = 0;
    char *buf = NULL;

    err_no = malloc_err(buf, 10);
    if (err_no)
    {
        buf = NULL;
        return err_no;
    }

    err_no = strcat_err(buf, "Hello, world!");
    if (err_no)
    {
        free(buf);
        buf = NULL;
        return err_no;
    }

    printf("%s\n", buf);
    free(buf);
    buf = NULL;

    return 0;
}

int malloc_err(void **ptr, int size)
{
    if (ptr == NULL)
    {
        return 1;
    }

    *ptr = malloc(size);
    if (*ptr == NULL)
    {
        return 1;
    }

    return 0;
}

int strcat_err(char *ptr, const char *str)
{
    if (ptr == NULL)
    {
        return 1;
    }

    strcat(ptr, str);
    if (ptr == NULL)
    {
        return 1;
    }

    return 0;
}