//Gemma-7B DATASET v1.0 Category: Metadata Extractor ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_BUFFER_SIZE 1024

void extract_metadata(char *file_path)
{
    FILE *fp;
    char buffer[MAX_BUFFER_SIZE];
    char key[MAX_BUFFER_SIZE];
    char value[MAX_BUFFER_SIZE];

    fp = fopen(file_path, "r");
    if (fp == NULL)
    {
        perror("Error opening file");
        return;
    }

    // Read the file until the end or a specific marker is found
    while (!feof(fp) && strstr(buffer, "Metadata:") == NULL)
    {
        fread(buffer, MAX_BUFFER_SIZE, 1, fp);
    }

    // Extract key-value pairs from the metadata section
    char *start = strstr(buffer, "Metadata:");
    if (start)
    {
        start += strlen("Metadata:");
        while (strchr(start, ':') && strchr(start, ';'))
        {
            char *key_end = strchr(start, ':');
            char *value_end = strchr(start, ';');

            memset(key, 0, MAX_BUFFER_SIZE);
            memcpy(key, start, key_end - start);

            memset(value, 0, MAX_BUFFER_SIZE);
            memcpy(value, key_end + 1, value_end - key_end - 1);

            printf("Key: %s, Value: %s\n", key, value);
            start = value_end + 1;
        }
    }

    fclose(fp);
}

int main()
{
    extract_metadata("/path/to/file.txt");
    return 0;
}