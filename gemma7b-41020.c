//Gemma-7B DATASET v1.0 Category: Metadata Extractor ; Style: lively
#include <stdio.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

void extract_metadata(char *filename)
{
    FILE *fp;
    char buffer[MAX_BUFFER_SIZE];
    char key[MAX_BUFFER_SIZE];
    char value[MAX_BUFFER_SIZE];
    int i, j, offset = 0;

    fp = fopen(filename, "r");
    if (fp == NULL)
    {
        return;
    }

    while (!feof(fp))
    {
        fgets(buffer, MAX_BUFFER_SIZE, fp);
        for (i = 0; buffer[i] != '\0'; i++)
        {
            // Skip comments and metadata delimiters
            if (buffer[i] == '#' || buffer[i] == '}' || buffer[i] == '}')
            {
                continue;
            }

            // Extract key-value pairs
            key[0] = '\0';
            value[0] = '\0';
            j = 0;
            for (offset = i; buffer[offset] != ':' && buffer[offset] != '\0'; offset++)
            {
                key[j] = buffer[offset];
                j++;
            }

            offset++;
            for (j = 0; buffer[offset] != '\0'; offset++)
            {
                value[j] = buffer[offset];
                j++;
            }

            printf("%s: %s\n", key, value);
        }
    }

    fclose(fp);
}

int main()
{
    extract_metadata("my_file.txt");
    return 0;
}