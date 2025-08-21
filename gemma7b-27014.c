//Gemma-7B DATASET v1.0 Category: Metadata Extractor ; Style: all-encompassing
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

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

    // Read the file contents
    fgets(buffer, MAX_BUFFER_SIZE, fp);

    // Search for metadata keys and values
    char *p = buffer;
    while (p)
    {
        // Find a key-value pair
        char *key_start = strstr(p, ":");
        if (key_start)
        {
            // Extract the key and value
            strncpy(key, key_start, key_start - p);
            key[key_start - p] = '\0';

            char *value_start = key_start + 1;
            char *value_end = strstr(value_start, ";");
            if (value_end)
            {
                strncpy(value, value_start, value_end - value_start);
                value[value_end - value_start] = '\0';
            }
            else
            {
                value[0] = '\0';
            }

            // Print the key-value pair
            printf("%s: %s\n", key, value);
        }

        // Move to the next key-value pair
        p = strstr(p, ":");
    }

    fclose(fp);
}

int main()
{
    extract_metadata("my_file.txt");

    return 0;
}