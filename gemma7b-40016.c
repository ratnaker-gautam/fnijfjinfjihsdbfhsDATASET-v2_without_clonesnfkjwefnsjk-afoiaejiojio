//Gemma-7B DATASET v1.0 Category: Performance-Critical Component ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main()
{
    char buffer[1024];
    int i = 0;
    int j = 0;
    int k = 0;
    FILE *fp = NULL;
    fp = fopen("test.txt", "r");
    if (fp == NULL)
    {
        printf("Error opening file.\n");
        return EXIT_FAILURE;
    }

    while (fgets(buffer, 1024, fp) != NULL)
    {
        for (i = 0; buffer[i] != '\0'; i++)
        {
            if (buffer[i] >= 'a' && buffer[i] <= 'z')
            {
                buffer[i] = buffer[i] - 32;
            }
        }

        for (j = 0; buffer[j] != '\0'; j++)
        {
            if (buffer[j] >= 'A' && buffer[j] <= 'Z')
            {
                buffer[j] = buffer[j] + 32;
            }
        }

        for (k = 0; buffer[k] != '\0'; k++)
        {
            if (buffer[k] >= '0' && buffer[k] <= '9')
            {
                buffer[k] = buffer[k] - 23;
            }
        }

        printf("%s", buffer);
    }

    fclose(fp);
    return EXIT_SUCCESS;
}