//Gemma-7B DATASET v1.0 Category: Metadata Extractor ; Style: happy
#include <stdio.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    FILE *fp;
    char *metadata_start = NULL;
    char *metadata_end = NULL;
    char *key_value_pair = NULL;
    char *key = NULL;
    char *value = NULL;

    fp = fopen("example.txt", "r");
    if (fp == NULL)
    {
        return -1;
    }

    // Read the file contents into the buffer
    fread(buffer, MAX_BUFFER_SIZE, 1, fp);

    // Search for the metadata start and end markers
    metadata_start = strstr(buffer, "Metadata:");
    if (metadata_start != NULL)
    {
        metadata_end = strstr(metadata_start, "End of Metadata:");
        if (metadata_end != NULL)
        {
            // Extract the key-value pairs from the metadata
            key_value_pair = strstr(metadata_start, "Key:");
            while (key_value_pair)
            {
                key = strstr(key_value_pair, "Key:");
                value = strstr(key_value_pair, "Value:");

                // Print the key-value pair
                printf("%s: %s\n", key, value);

                // Find the next key-value pair
                key_value_pair = strstr(key_value_pair, "Key:");
            }
        }
    }

    fclose(fp);

    return 0;
}