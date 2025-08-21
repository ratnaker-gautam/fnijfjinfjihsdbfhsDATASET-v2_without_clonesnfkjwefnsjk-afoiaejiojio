//Gemma-7B DATASET v1.0 Category: Metadata Extractor ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <ctype.h>

void extract_metadata(char *str)
{
    char *ptr = str;
    char key[256], value[256];
    int i = 0, flag = 0, found = 0;

    while (*ptr)
    {
        // Ignore comments and strings
        if (*ptr == '/' || *ptr == '"')
        {
            ptr++;
            continue;
        }

        // Search for key-value pairs
        if (isspace(*ptr) && flag == 0)
        {
            key[i] = '\0';
            i = 0;
            flag = 1;
        }
        else if (isalnum(*ptr))
        {
            key[i] = *ptr;
            i++;
        }

        // Extract value
        if (*ptr == ':')
        {
            value[i] = '\0';
            i = 0;
            flag = 0;
            found = 1;
        }
        else if (isspace(*ptr))
        {
            value[i] = '\0';
            i = 0;
            flag = 0;
        }
        else
        {
            value[i] = *ptr;
            i++;
        }

        ptr++;
    }

    // Print extracted metadata
    if (found)
    {
        printf("Key: %s, Value: %s\n", key, value);
    }
}

int main()
{
    char str[] = "This is a text with some metadata: name=John Doe, age=30, address=123 Main St.";

    extract_metadata(str);

    return 0;
}