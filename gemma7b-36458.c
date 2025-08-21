//Gemma-7B DATASET v1.0 Category: Metadata Extractor ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE] = "";
    char *p_buffer = buffer;
    char *p_start = NULL;
    char *p_end = NULL;
    char *p_metadata = NULL;
    int i = 0;
    int metadata_found = 0;

    // Get the text from the user
    printf("Enter text: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Search for the start of the metadata
    p_start = strstr(buffer, "Metadata:");
    if (p_start)
    {
        // Move the pointer to the beginning of the metadata
        p_start = strchr(p_start, ':') + 1;

        // Search for the end of the metadata
        p_end = strstr(p_start, "}");
        if (p_end)
        {
            // Extract the metadata
            p_metadata = malloc(p_end - p_start);
            memcpy(p_metadata, p_start, p_end - p_start);

            // Print the metadata
            printf("Metadata: \n");
            printf("%s", p_metadata);

            // Free the memory allocated for the metadata
            free(p_metadata);
            metadata_found = 1;
        }
    }

    // If no metadata was found, print an error message
    if (!metadata_found)
    {
        printf("No metadata found.\n");
    }

    return 0;
}