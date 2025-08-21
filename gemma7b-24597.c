//Gemma-7B DATASET v1.0 Category: Metadata Extractor ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

void extract_metadata(char *filename)
{
    FILE *fp;
    char buffer[MAX_BUFFER_SIZE];
    int i, j, k;
    char key[MAX_BUFFER_SIZE], value[MAX_BUFFER_SIZE];

    fp = fopen(filename, "r");
    if (fp == NULL)
    {
        return;
    }

    i = 0;
    while (!feof(fp))
    {
        fgets(buffer, MAX_BUFFER_SIZE, fp);
        for (j = 0; buffer[j] != '\0'; j++)
        {
            if (buffer[j] == ':')
            {
                key[i] = '\0';
                i = 0;
                j++;
            }
            else
            {
                value[i] = buffer[j];
                i++;
            }
        }
        key[i] = '\0';
        value[i] = '\0';

        printf("Key: %s, Value: %s\n", key, value);
    }

    fclose(fp);
}

int main()
{
    extract_metadata("example.txt");
    return 0;
}