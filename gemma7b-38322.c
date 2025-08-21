//Gemma-7B DATASET v1.0 Category: Metadata Extractor ; Style: realistic
#include <stdio.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    char *pBuffer = buffer;
    char *pMeta = NULL;
    char *pValue = NULL;
    int i = 0;
    int n = 0;

    printf("Enter a text document:\n");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Extract metadata
    pMeta = strstr(buffer, "Metadata:");
    if (pMeta)
    {
        // Find the key-value pairs
        pValue = strstr(pMeta, ":");
        if (pValue)
        {
            n = 0;
            while ((pValue = strstr(pMeta, ":")) != NULL)
            {
                // Extract the key-value pair
                char key[MAX_BUFFER_SIZE];
                char value[MAX_BUFFER_SIZE];
                strncpy(key, pMeta, pValue - pMeta);
                key[pValue - pMeta] = '\0';
                strncpy(value, pValue + 1, MAX_BUFFER_SIZE - 1);
                value[MAX_BUFFER_SIZE - 1] = '\0';

                // Print the key-value pair
                printf("Key: %s, Value: %s\n", key, value);

                // Increment the counter
                n++;
            }

            // Print the number of key-value pairs
            printf("Total number of key-value pairs: %d\n", n);
        }
    }

    return 0;
}