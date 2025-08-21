//Gemma-7B DATASET v1.0 Category: Metadata Extractor ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>
#include <ctype.h>

void extract_metadata(char *filename)
{
    FILE *fp;
    char line[1024];
    char key[256], value[256];
    int i, found = 0;

    fp = fopen(filename, "r");
    if (fp == NULL)
    {
        return;
    }

    while (fgets(line, 1024, fp) != NULL)
    {
        for (i = 0; line[i] != '\0'; i++)
        {
            if (isspace(line[i]) && found == 0)
            {
                key[0] = '\0';
                value[0] = '\0';
                i++;

                while (!isspace(line[i]) && line[i] != '\0')
                {
                    key[i - 1] = line[i];
                    i++;
                }

                while (!isspace(line[i]) && line[i] != '\0')
                {
                    value[i - 1] = line[i];
                    i++;
                }

                if (key[0] && value[0])
                {
                    printf("%s: %s\n", key, value);
                    found = 1;
                }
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