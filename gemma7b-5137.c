//Gemma-7B DATASET v1.0 Category: Metadata Extractor ; Style: real-life
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    char *metadata_start = NULL;
    char *metadata_end = NULL;
    char *key_value_pair_start = NULL;
    char *key_value_pair_end = NULL;
    char key[256];
    char value[256];

    // Read the file containing the metadata
    FILE *file = fopen("metadata.txt", "r");
    if (file == NULL)
    {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Get the start and end of the metadata section
    fgets(buffer, MAX_BUFFER_SIZE, file);
    metadata_start = strstr(buffer, "Metadata:");
    if (metadata_start != NULL)
    {
        metadata_start = metadata_start + strlen("Metadata:");
        metadata_end = strstr(metadata_start, "End of Metadata");
    }

    // Extract key-value pairs
    if (metadata_start != NULL && metadata_end != NULL)
    {
        key_value_pair_start = strstr(metadata_start, "Key:") + strlen("Key:");
        key_value_pair_end = metadata_end;

        // Iterate over the key-value pairs
        while (key_value_pair_start != NULL)
        {
            key[0] = '\0';
            value[0] = '\0';

            // Extract the key and value
            strncpy(key, key_value_pair_start, MAX_BUFFER_SIZE);
            key_value_pair_start = strstr(key_value_pair_start, ":");
            if (key_value_pair_start != NULL)
            {
                key_value_pair_start = key_value_pair_start + 1;
                strncpy(value, key_value_pair_start, MAX_BUFFER_SIZE);
            }

            // Print the key-value pair
            printf("%s: %s\n", key, value);
        }
    }

    fclose(file);
    return EXIT_SUCCESS;
}