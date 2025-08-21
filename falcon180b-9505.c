//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

// Function to extract metadata from a file
void extract_metadata(char *filename)
{
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char *author = NULL;
    char *title = NULL;
    char *date = NULL;

    file = fopen(filename, "r");
    if (file == NULL)
    {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL)
    {
        if (strstr(line, "Author:") == line)
        {
            author = strtok(line, ":");
            author = strtok(NULL, ":");
        }
        else if (strstr(line, "Title:") == line)
        {
            title = strtok(line, ":");
            title = strtok(NULL, ":");
        }
        else if (strstr(line, "Date:") == line)
        {
            date = strtok(line, ":");
            date = strtok(NULL, ":");
        }
    }

    fclose(file);

    printf("Author: %s\n", author);
    printf("Title: %s\n", title);
    printf("Date: %s\n", date);
}

int main(int argc, char *argv[])
{
    if (argc!= 2)
    {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    extract_metadata(argv[1]);

    return 0;
}