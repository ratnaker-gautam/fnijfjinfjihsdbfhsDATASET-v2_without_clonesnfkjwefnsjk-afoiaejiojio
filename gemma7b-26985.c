//Gemma-7B DATASET v1.0 Category: Data mining ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>

int main()
{
    char buffer[1024];
    FILE *fp;
    int i = 0, j = 0, k = 0, l = 0;
    struct stat st;

    fp = fopen("secret.txt", "r");
    if (fp == NULL)
    {
        perror("Error opening file");
        exit(1);
    }

    while (fgets(buffer, 1024, fp) != NULL)
    {
        i = 0;
        j = 0;
        k = 0;
        l = 0;

        for (i = 0; buffer[i] != '\0'; i++)
        {
            if (buffer[i] >= 'a' && buffer[i] <= 'z')
            {
                j++;
            }
            if (buffer[i] >= 'A' && buffer[i] <= 'Z')
            {
                k++;
            }
            if (buffer[i] >= '0' && buffer[i] <= '9')
            {
                l++;
            }
        }

        if (j > k && k > l)
        {
            printf("Warning: potential code injection detected.\n");
        }
    }

    fclose(fp);

    return 0;
}