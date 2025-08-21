//Gemma-7B DATASET v1.0 Category: Text processing ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>

int main()
{
    char str1[] = "This is a string";
    char str2[] = "This is another string";
    char str3[] = "They are the same";
    char str4[] = "They are different";

    // Compare strings using strcmp()
    int cmp = strcmp(str1, str2);

    // Print the comparison result
    if (cmp == 0)
    {
        printf("Strings are equal\n");
    }
    else
    {
        printf("Strings are not equal\n");
    }

    // Compare strings using strcmp()
    cmp = strcmp(str2, str3);

    // Print the comparison result
    if (cmp == 0)
    {
        printf("Strings are equal\n");
    }
    else
    {
        printf("Strings are not equal\n");
    }

    // Compare strings using strncmp()
    cmp = strncmp(str3, str4, 10);

    // Print the comparison result
    if (cmp == 0)
    {
        printf("Strings are equal\n");
    }
    else
    {
        printf("Strings are not equal\n");
    }

    return 0;
}