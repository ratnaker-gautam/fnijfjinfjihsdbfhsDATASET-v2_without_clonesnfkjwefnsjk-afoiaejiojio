//Gemma-7B DATASET v1.0 Category: Metadata Extractor ; Style: retro
#include <stdio.h>
#include <string.h>
#include <ctype.h>

void extract_metadata(char *filename)
{
    FILE *fp;
    char line[1024];
    char key[256];
    char value[256];
    int i, j, found = 0;

    fp = fopen(filename, "r");
    if (fp == NULL)
    {
        return;
    }

    while (fgets(line, 1024, fp) != NULL)
    {
        for (i = 0; line[i] != '\0'; i++)
        {
            if (line[i] == ':' && !found)
            {
                key[0] = '\0';
                j = i + 1;
                while (line[j] != ':' && line[j] != '\0')
                {
                    key[j - i - 1] = line[j];
                    j++;
                }
                key[j - i - 1] = '\0';

                value[0] = '\0';
                j = i + 1;
                while (line[j] != '\0')
                {
                    value[j - i - 1] = line[j];
                    j++;
                }
                value[j - i - 1] = '\0';

                printf("%s: %s\n", key, value);
                found = 1;
            }
        }
    }

    fclose(fp);
}

int main()
{
    extract_metadata("my_file.txt");
    return 0;
}