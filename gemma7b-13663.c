//Gemma-7B DATASET v1.0 Category: Binary Converter ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char *s = "The quick brown fox jumps over the lazy dog.";
    int n = strlen(s);
    int i = 0;
    int b = 0;
    int c = 0;
    int d = 0;
    int e = 0;
    int f = 0;

    for (i = 0; i < n; i++)
    {
        switch (s[i])
        {
            case '0':
                b = 1;
                break;
            case '1':
                c = 1;
                break;
            case '2':
                d = 1;
                break;
            case '3':
                e = 1;
                break;
            case '4':
                f = 1;
                break;
        }

        if (b || c || d || e || f)
        {
            printf("Binary: ");
            if (b) printf("1 ");
            if (c) printf("2 ");
            if (d) printf("3 ");
            if (e) printf("4 ");
            if (f) printf("5 ");
            printf("\n");
        }
    }

    return 0;
}