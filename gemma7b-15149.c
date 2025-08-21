//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void sc(char **a, int b)
{
    int i = 0, n = 0, op = 0, result = 0;
    char c;

    if (b == 0)
    {
        printf("%d", result);
        return;
    }

    for (; a[i] != '\0'; i++)
    {
        if (a[i] >= 'a' && a[i] <= 'z')
        {
            op = 1;
            n = n * 10 + a[i] - 'a' + 1;
        }
        else if (a[i] >= 'A' && a[i] <= 'Z')
        {
            op = 1;
            n = n * 10 + a[i] - 'A' + 1;
        }
        else if (a[i] >= '0' && a[i] <= '9')
        {
            n = n * 10 + a[i] - '0';
        }
        else if (a[i] == '+')
        {
            result = result + n;
            op = 0;
            n = 0;
        }
        else if (a[i] == '-')
        {
            result = result - n;
            op = 0;
            n = 0;
        }
        else if (a[i] == '*')
        {
            result = result * n;
            op = 0;
            n = 0;
        }
        else if (a[i] == '/')
        {
            result = result / n;
            op = 0;
            n = 0;
        }
    }

    if (op == 1)
    {
        sc(a, b - 1);
    }

    return;
}

int main()
{
    char *a = "23+4*5-6/";
    sc(a, strlen(a));

    return 0;
}