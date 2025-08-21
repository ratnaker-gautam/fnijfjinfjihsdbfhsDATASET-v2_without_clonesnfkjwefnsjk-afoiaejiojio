//Gemma-7B DATASET v1.0 Category: Metadata Extractor ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#pragma pack(1)

typedef struct _MetadataEntry
{
    char key[64];
    char value[1024];
} MetadataEntry;

#define MAX_ENTRIES 1024

int main()
{
    MetadataEntry entries[MAX_ENTRIES];
    int i = 0;
    FILE *fp = fopen("metadata.txt", "r");
    if (fp == NULL)
    {
        return EXIT_FAILURE;
    }

    char line[2048];
    while (fgets(line, 2048, fp) != NULL)
    {
        char *key = strchr(line, ':');
        if (key)
        {
            key = key + 1;
            strcpy(entries[i].key, key);

            char *value = strchr(line, '=');
            if (value)
            {
                value = value + 1;
                strcpy(entries[i].value, value);
            }

            i++;
        }
    }

    fclose(fp);

    for (i = 0; i < MAX_ENTRIES; i++)
    {
        if (entries[i].key[0] != '\0')
        {
            printf("%s: %s\n", entries[i].key, entries[i].value);
        }
    }

    return EXIT_SUCCESS;
}