//Gemma-7B DATASET v1.0 Category: Metadata Extractor ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    char *metadata_start = NULL;
    char *metadata_end = NULL;
    char *key_value_pair = NULL;
    int i = 0;
    int key_value_pair_count = 0;
    FILE *fp = NULL;

    // Open the file
    fp = fopen("test.txt", "r");
    if (fp == NULL)
    {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Read the file into the buffer
    fread(buffer, MAX_BUFFER_SIZE, 1, fp);

    // Close the file
    fclose(fp);

    // Search for the metadata start and end markers
    metadata_start = strstr(buffer, "Metadata:");
    if (metadata_start != NULL)
    {
        metadata_end = strstr(metadata_start, "END");
        if (metadata_end != NULL)
        {
            // Extract the key-value pairs
            key_value_pair = strstr(metadata_start, "=");
            while (key_value_pair != NULL)
            {
                key_value_pair_count++;
                key_value_pair = strstr(key_value_pair, "=");
                if (key_value_pair != NULL)
                {
                    char key[MAX_BUFFER_SIZE];
                    char value[MAX_BUFFER_SIZE];

                    // Extract the key and value
                    strncpy(key, key_value_pair, key_value_pair - metadata_start);
                    strncpy(value, key_value_pair + 1, value - key_value_pair - 1);

                    // Print the key-value pair
                    printf("Key: %s, Value: %s\n", key, value);
                }
            }

            // Print the number of key-value pairs
            printf("Number of key-value pairs: %d\n", key_value_pair_count);
        }
    }

    return EXIT_SUCCESS;
}