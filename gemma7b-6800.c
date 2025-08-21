//Gemma-7B DATASET v1.0 Category: Building a CSV Reader ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct CSVReader
{
    FILE* file;
    char** buffer;
    int rows;
    int cols;
} CSVReader;

CSVReader* csv_reader_init(char* filename)
{
    CSVReader* reader = malloc(sizeof(CSVReader));

    reader->file = fopen(filename, "r");
    if (reader->file == NULL)
    {
        return NULL;
    }

    reader->buffer = NULL;
    reader->rows = 0;
    reader->cols = 0;

    return reader;
}

void csv_reader_read(CSVReader* reader)
{
    char line[MAX_BUFFER_SIZE];
    char** new_buffer = NULL;

    while (fgets(line, MAX_BUFFER_SIZE, reader->file) != NULL)
    {
        reader->rows++;

        if (reader->cols == 0)
        {
            char* token = strtok(line, ",");
            while (token)
            {
                reader->cols++;
                new_buffer = realloc(reader->buffer, reader->rows * (reader->cols + 1) * sizeof(char*));
                reader->buffer = new_buffer;
                reader->buffer[reader->rows - 1] = strdup(token);
                token = strtok(NULL, ",");
            }
        }
        else
        {
            new_buffer = realloc(reader->buffer, reader->rows * (reader->cols + 1) * sizeof(char*));
            reader->buffer = new_buffer;
            reader->buffer[reader->rows - 1] = strdup(line);
        }
    }

    fclose(reader->file);
}

int main()
{
    CSVReader* reader = csv_reader_init("data.csv");
    csv_reader_read(reader);

    for (int r = 0; r < reader->rows; r++)
    {
        for (int c = 0; c < reader->cols; c++)
        {
            printf("%s ", reader->buffer[r][c]);
        }
        printf("\n");
    }

    free(reader->buffer);
    free(reader);

    return 0;
}