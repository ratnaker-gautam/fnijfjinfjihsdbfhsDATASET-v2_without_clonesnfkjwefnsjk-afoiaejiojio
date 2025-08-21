//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: portable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 256

int main()
{
    char line[MAX_LINE_LENGTH];
    FILE *fp;

    fp = fopen("test.c", "r");
    if (fp == NULL)
    {
        perror("Error opening file");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, fp) != NULL)
    {
        // Remove comments and whitespace
        char *p = line;
        while (*p)
        {
            if (*p == '/' && p[1] == '/')
            {
                *p = '\0';
            }
            else if (*p == ' ' && p[0] != '/' && p[0] != '#')
            {
                *p = '\0';
            }
            p++;
        }

        // Indent lines starting with a letter
        int i = 0;
        for (p = line; *p; p++)
        {
            if (i == 0 && *p >= 'a' && *p <= 'z')
            {
                for (int j = 0; j < i; j++)
                {
                    fprintf(stdout, " ");
                }
            }
            i++;
        }

        // Print the line
        printf("%s\n", line);
    }

    fclose(fp);
    return 0;
}