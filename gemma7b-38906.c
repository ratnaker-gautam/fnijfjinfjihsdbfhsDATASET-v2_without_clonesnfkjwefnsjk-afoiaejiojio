//Gemma-7B DATASET v1.0 Category: Benchmarking ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRING_LENGTH 1024

void itoa(int num, char *str);
void strcat_r(char *dest, const char *src);

int main()
{
    char str[MAX_STRING_LENGTH];
    int i, n;

    n = rand() % 1000;
    itoa(n, str);

    for (i = 0; str[i] != '\0'; i++)
    {
        printf("%c ", str[i]);
    }

    printf("\n");

    strcat_r(str, "The number is:");

    for (i = 0; str[i] != '\0'; i++)
    {
        printf("%c ", str[i]);
    }

    printf("\n");

    return 0;
}

void itoa(int num, char *str)
{
    int i = 0;
    char num_str[11];

    itoa(num, num_str);

    while (num_str[i] != '\0')
    {
        str[i] = num_str[i];
        i++;
    }

    str[i] = '\0';
}

void strcat_r(char *dest, const char *src)
{
    int dest_len = strlen(dest);
    int src_len = strlen(src);

    dest = (char *)realloc(dest, dest_len + src_len + 1);

    strcat(dest, src);

    return;
}