//Gemma-7B DATASET v1.0 Category: String manipulation ; Style: imaginative
#include <stdio.h>
#include <string.h>

int main()
{
    char str[] = "The quick brown fox jumps over the lazy dog.";
    char pat[] = "quick";

    // Replace all occurrences of "quick" with "slow" in str
    strreplace(str, pat, "slow");

    // Print the modified str
    printf("%s\n", str);

    return 0;
}

void strreplace(char *str, char *pat, char *rep)
{
    int i, j, k, l, n, found = 0;
    char *p, *q;

    n = strlen(str);
    p = str;

    // Allocate memory for the replacement string
    q = malloc(n + 1);

    // Loop over the string and find all occurrences of pat
    for (i = 0; i < n; i++)
    {
        if (strstr(p, pat) == p)
        {
            found = 1;
            k = 0;
            l = strlen(rep);

            // Replace pat with rep
            for (j = i; j < i + l; j++)
            {
                q[k++] = str[j];
            }

            // Update str
            memcpy(p, q, k);

            // Free the temporary memory
            free(q);

            // Increment i to skip the replaced pat
            i += l - 1;
        }
        else
        {
            q[k++] = str[i];
        }
    }

    // If pat was not found, return the original str
    if (!found)
    {
        strcpy(str, p);
    }

    return;
}