//Gemma-7B DATASET v1.0 Category: Metadata Extractor ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#pragma warning(disable: 4996)

int main()
{
    char* str1 = "This is a string with C Metadata Extractor";
    char* str2 = "This string has a lot of metadata";
    char* str3 = "This string has no metadata";

    // Define a function to extract metadata from a string
    char* extractMetadata(char* str)
    {
        char* ptr = str;
        char* metadata = NULL;

        // Iterate over the string to find the metadata
        while (ptr && *ptr)
        {
            if (*ptr == '{' && ptr[1] == '}')
            {
                metadata = ptr + 1;
                break;
            }
            ptr++;
        }

        // Return the metadata
        return metadata;
    }

    // Extract metadata from the three strings
    char* metadata1 = extractMetadata(str1);
    char* metadata2 = extractMetadata(str2);
    char* metadata3 = extractMetadata(str3);

    // Print the metadata
    if (metadata1)
    {
        printf("Metadata in str1: %s\n", metadata1);
    }
    if (metadata2)
    {
        printf("Metadata in str2: %s\n", metadata2);
    }
    if (metadata3)
    {
        printf("Metadata in str3: %s\n", metadata3);
    }

    return 0;
}