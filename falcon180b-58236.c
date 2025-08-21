//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_COLUMNS 100

typedef struct {
    char delimiter;
    int column_count;
    char *column_names[MAX_COLUMNS];
    FILE *file;
} CSVReader;

int add_column(CSVReader *reader, char *name) {
    if (reader->column_count >= MAX_COLUMNS) {
        return -1;
    }
    reader->column_names[reader->column_count++] = strdup(name);
    return 0;
}

int read_header(CSVReader *reader) {
    char line[MAX_LINE_LENGTH];
    char *token;
    int column_count = 0;
    while (fgets(line, MAX_LINE_LENGTH, reader->file)!= NULL) {
        token = strtok(line, ",");
        while (token!= NULL) {
            add_column(reader, token);
            column_count++;
            token = strtok(NULL, ",");
        }
        if (column_count == 0) {
            printf("Error: empty header row\n");
            return -1;
        }
        break;
    }
    reader->delimiter = line[strcspn(line, ",")];
    reader->column_count = column_count;
    return 0;
}

int read_row(CSVReader *reader, int column_index, char **value) {
    char line[MAX_LINE_LENGTH];
    char *token;
    int i = 0;
    while (fgets(line, MAX_LINE_LENGTH, reader->file)!= NULL) {
        token = strtok(line, reader->delimiter);
        while (token!= NULL) {
            if (i == column_index) {
                *value = strdup(token);
                return 0;
            }
            i++;
            token = strtok(NULL, reader->delimiter);
        }
    }
    return -1;
}

int main() {
    CSVReader reader;
    char *filename = "data.csv";
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file '%s'\n", filename);
        return 1;
    }
    reader.file = file;
    if (read_header(&reader)!= 0) {
        fclose(file);
        return 1;
    }
    char *value;
    int column_index = 0;
    while (fscanf(file, "%*c")!= EOF) {
        if (read_row(&reader, column_index++, &value)!= 0) {
            fclose(file);
            return 1;
        }
        printf("%s = %s\n", reader.column_names[column_index - 1], value);
    }
    fclose(file);
    return 0;
}