//Gemma-7B DATASET v1.0 Category: Building a CSV Reader ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct CSVReader
{
    FILE *fp;
    char **buffer;
    int bufferSize;
    int currentLine;
    int currentColumn;
} CSVReader;

CSVReader *csvReader_init(char *filename)
{
    CSVReader *reader = malloc(sizeof(CSVReader));
    reader->fp = fopen(filename, "r");
    reader->bufferSize = MAX_BUFFER_SIZE;
    reader->buffer = malloc(reader->bufferSize * sizeof(char *));
    reader->currentLine = 0;
    reader->currentColumn = 0;

    return reader;
}

void csvReader_readNextLine(CSVReader *reader)
{
    char line[MAX_BUFFER_SIZE];
    int lineLength = 0;

    fgets(line, MAX_BUFFER_SIZE, reader->fp);

    if (lineLength == 0)
    {
        return;
    }

    reader->buffer[reader->currentLine] = malloc(lineLength * sizeof(char));
    strcpy(reader->buffer[reader->currentLine], line);

    reader->currentLine++;
}

char **csvReader_getColumn(CSVReader *reader, int column)
{
    char **columnData = malloc((reader->currentLine - 1) * sizeof(char *));

    for (int i = 0; i < reader->currentLine - 1; i++)
    {
        columnData[i] = strchr(reader->buffer[i], ',') + 1;
    }

    return columnData;
}

void csvReader_free(CSVReader *reader)
{
    fclose(reader->fp);
    free(reader->buffer);
    free(reader);
}

int main()
{
    CSVReader *reader = csvReader_init("data.csv");

    csvReader_readNextLine(reader);

    char **columnData = csvReader_getColumn(reader, 2);

    for (int i = 0; columnData[i] != NULL; i++)
    {
        printf("%s\n", columnData[i]);
    }

    csvReader_free(reader);

    return 0;
}