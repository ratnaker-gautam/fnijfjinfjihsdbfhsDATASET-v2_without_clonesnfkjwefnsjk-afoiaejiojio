//Gemma-7B DATASET v1.0 Category: Metadata Extractor ; Style: careful
#include <stdio.h>
#include <string.h>

void extract_metadata(char *filename)
{
    FILE *fp;
    char line[1024];
    char **metadata = NULL;
    int i = 0;

    fp = fopen(filename, "r");
    if (fp == NULL)
    {
        return;
    }

    // Read lines from the file until a line starting with "Metadata:" is found
    while (fgets(line, 1024, fp) != NULL)
    {
        if (strstr(line, "Metadata:") == line)
        {
            break;
        }
    }

    // Extract metadata lines from the file
    while (fgets(line, 1024, fp) != NULL)
    {
        if (line[0] != '#')
        {
            metadata = realloc(metadata, (i + 1) * sizeof(char *));
            metadata[i++] = strdup(line);
        }
    }

    fclose(fp);

    // Print the extracted metadata
    for (i = 0; i < i; i++)
    {
        printf("%s\n", metadata[i]);
    }

    free(metadata);
}

int main()
{
    extract_metadata("example.txt");

    return 0;
}