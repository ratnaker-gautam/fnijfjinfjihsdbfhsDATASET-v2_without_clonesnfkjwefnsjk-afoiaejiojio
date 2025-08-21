//Gemma-7B DATASET v1.0 Category: Text processing ; Style: careful
#include <stdio.h>
#include <string.h>

void main()
{
    char str1[] = "Hello, world!";
    char str2[] = "Welcome to the world of C!";

    printf("Original string: %s\n", str1);
    printf("Original string: %s\n", str2);

    char *ptr = str1;
    while (*ptr)
    {
        printf("%c ", *ptr);
        ptr++;
    }

    printf("\n");

    char str3[100] = "This is a long string that will be wrapped into multiple lines.";
    int len = 0;
    ptr = str3;
    while (*ptr)
    {
        len++;
        if (len % 20 == 0)
        {
            printf("%s\n", ptr);
            ptr++;
        }
        else
        {
            ptr++;
        }
    }

    printf("\n");

    char str4[] = "Hello, world! This is a string that will be reversed.";
    int i = 0;
    ptr = str4;
    while (*ptr)
    {
        str4[i] = *ptr;
        i++;
        ptr++;
    }

    printf("Reversed string: %s\n", str4);
}