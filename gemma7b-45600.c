//Gemma-7B DATASET v1.0 Category: Metadata Extractor ; Style: enthusiastic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_TOKENS 1024

void extract_metadata(char *filename)
{
    char **tokens = NULL;
    char line[2048];
    FILE *fp;
    int i = 0;

    fp = fopen(filename, "r");
    if (fp == NULL)
    {
        return;
    }

    tokens = malloc(MAX_TOKENS * sizeof(char *));
    if (tokens == NULL)
    {
        fclose(fp);
        return;
    }

    while (fgets(line, 2048, fp) != NULL)
    {
        char *token = strtok(line, ":");
        while (token)
        {
            tokens[i++] = strdup(token);
            token = strtok(NULL, ":");
        }
    }

    fclose(fp);

    for (i = 0; tokens[i] != NULL; i++)
    {
        printf("%s: %s\n", tokens[i], tokens[i+1]);
    }

    free(tokens);
}

int main()
{
    extract_metadata("my_file.txt");

    return 0;
}