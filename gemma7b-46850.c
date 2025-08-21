//Gemma-7B DATASET v1.0 Category: Building a CSV Reader ; Style: imaginative
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

typedef struct CSVReader
{
    FILE *file;
    char **buffer;
    int bufferSize;
    int currentLine;
    int columns;
} CSVReader;

CSVReader *createCSVReader(char *fileName)
{
    CSVReader *reader = malloc(sizeof(CSVReader));
    reader->file = fopen(fileName, "r");
    reader->buffer = NULL;
    reader->bufferSize = MAX_BUFFER_SIZE;
    reader->currentLine = 0;
    reader->columns = 0;

    return reader;
}

void readCSVLine(CSVReader *reader, char **line)
{
    if (reader->bufferSize == reader->currentLine)
    {
        reader->bufferSize *= 2;
        reader->buffer = realloc(reader->buffer, reader->bufferSize * sizeof(char *));
    }

    line = reader->buffer[reader->currentLine++] = malloc(MAX_BUFFER_SIZE);
    fscanf(reader->file, "%[^\n]%*c", line);
}

int getCSVColumnCount(CSVReader *reader)
{
    if (reader->columns == 0)
    {
        char line[MAX_BUFFER_SIZE];
        readCSVLine(reader, line);
        char *columnPtr = line;
        reader->columns = 0;
        while (*columnPtr)
        {
            columnPtr++;
            reader->columns++;
        }
    }

    return reader->columns;
}

int main()
{
    CSVReader *reader = createCSVReader("example.csv");

    char **line = NULL;
    readCSVLine(reader, line);

    int columns = getCSVColumnCount(reader);

    printf("Number of columns: %d\n", columns);

    free(line);
    fclose(reader->file);
    free(reader);

    return 0;
}