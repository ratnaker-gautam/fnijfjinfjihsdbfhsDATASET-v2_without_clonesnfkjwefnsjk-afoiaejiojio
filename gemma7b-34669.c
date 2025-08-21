//Gemma-7B DATASET v1.0 Category: Metadata Extractor ; Style: energetic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE] = "";
    char key[MAX_BUFFER_SIZE] = "";
    char value[MAX_BUFFER_SIZE] = "";

    // Read the metadata from the file
    FILE* file = fopen("metadata.txt", "r");
    if (file)
    {
        // Read the file contents into the buffer
        int read_size = fread(buffer, 1, MAX_BUFFER_SIZE, file);

        // Close the file
        fclose(file);

        // Process the metadata
        char* line = strtok(buffer, "\n");
        while (line)
        {
            // Extract the key-value pair
            char* key_start = strchr(line, ":");
            if (key_start)
            {
                *key_start = '\0';
                strcpy(key, line);

                // Extract the value
                char* value_start = key_start + 1;
                char* value_end = strchr(value_start, "\n");
                if (value_end)
                {
                    *value_end = '\0';
                    strcpy(value, value_start);
                }

                // Print the key-value pair
                printf("%s: %s\n", key, value);
            }

            // Get the next line
            line = strtok(NULL, "\n");
        }
    }

    return 0;
}