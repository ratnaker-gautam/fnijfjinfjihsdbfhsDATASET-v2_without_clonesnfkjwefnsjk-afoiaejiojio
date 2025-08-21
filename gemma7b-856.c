//Gemma-7B DATASET v1.0 Category: Metadata Extractor ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE] = "";
    char *metadata_start = NULL;
    char *metadata_end = NULL;
    char *key_value_pair_start = NULL;
    char *key_value_pair_end = NULL;
    char *key = NULL;
    char *value = NULL;
    FILE *fp = NULL;

    // Open the file
    fp = fopen("example.txt", "r");

    // Read the file into the buffer
    if (fp)
    {
        fread(buffer, MAX_BUFFER_SIZE, 1, fp);
        fclose(fp);
    }

    // Search for the metadata start and end tags
    metadata_start = strstr(buffer, "<metadata>");
    metadata_end = strstr(buffer, "</metadata>");

    // If the metadata is found, extract the key-value pairs
    if (metadata_start && metadata_end)
    {
        key_value_pair_start = metadata_start + strlen("<metadata>");
        key_value_pair_end = metadata_end;

        // Iterate over the key-value pairs
        while (key_value_pair_start < key_value_pair_end)
        {
            key = strstr(key_value_pair_start, "<key>");
            value = strstr(key_value_pair_start, "<value>");

            // Extract the key and value
            if (key && value)
            {
                printf("%s: %s\n", key, value);
            }

            // Move to the next key-value pair
            key_value_pair_start = strstr(key_value_pair_start, "</key>");
            key_value_pair_start = strstr(key_value_pair_start, "</value>");
        }
    }

    return 0;
}