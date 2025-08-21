//Gemma-7B DATASET v1.0 Category: Metadata Extractor ; Style: careful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    char *meta_data_start = NULL;
    char *meta_data_end = NULL;
    char *key_value_pair_start = NULL;
    char *key_value_pair_end = NULL;
    char *key = NULL;
    char *value = NULL;
    int i = 0;
    FILE *fp = NULL;

    // Open the file
    fp = fopen("test.txt", "r");
    if (fp == NULL)
    {
        perror("Error opening file");
        exit(1);
    }

    // Read the file contents into the buffer
    fread(buffer, MAX_BUFFER_SIZE, 1, fp);

    // Close the file
    fclose(fp);

    // Find the start of the metadata
    meta_data_start = strstr(buffer, "Metadata:");

    // If the metadata is found, find the end of the metadata
    if (meta_data_start)
    {
        meta_data_end = strstr(meta_data_start, "End of Metadata:");
    }

    // If the metadata is found, extract the key-value pairs
    if (meta_data_start && meta_data_end)
    {
        key_value_pair_start = strstr(meta_data_start, "Key:") + 5;
        key_value_pair_end = meta_data_end;

        // Iterate over the key-value pairs
        while (key_value_pair_start && key_value_pair_end)
        {
            key = strstr(key_value_pair_start, ":");
            value = strstr(key, ";") ? strstr(key, ";") : key_value_pair_end;

            // Print the key-value pair
            printf("%s: %s\n", key, value);

            // Move to the next key-value pair
            key_value_pair_start = strstr(value, "Key:") + 5;
        }
    }

    return 0;
}