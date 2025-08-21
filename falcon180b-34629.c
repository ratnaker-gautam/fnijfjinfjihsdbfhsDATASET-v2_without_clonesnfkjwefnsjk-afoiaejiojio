//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LINE_SIZE 1024
#define MAX_COLUMNS 100
#define MAX_ROWS 1000

typedef struct {
    char **data;
    int num_rows;
    int num_columns;
} CSVData;

CSVData *read_csv(const char *filename) {
    FILE *fp;
    char line[MAX_LINE_SIZE];
    CSVData *csv_data = NULL;
    int num_rows = 0;
    int num_columns = 0;
    char **row_data = NULL;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: Unable to open file %s\n", filename);
        return NULL;
    }

    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        int row_size = strlen(line);
        if (row_size == 0 || line[row_size - 1] == '\n') {
            row_size--;
        }
        row_data = realloc(row_data, sizeof(char *) * (num_rows + 1));
        row_data[num_rows] = malloc((row_size + 1) * sizeof(char));
        strncpy(row_data[num_rows], line, row_size);
        row_data[num_rows][row_size] = '\0';
        num_rows++;
        if (num_columns == 0) {
            num_columns = count_columns(row_data[0]);
        } else {
            int new_columns = count_columns(row_data[num_rows - 1]);
            if (new_columns!= num_columns) {
                printf("Error: Inconsistent number of columns\n");
                free_csv_data(csv_data);
                csv_data = NULL;
                return NULL;
            }
        }
    }

    csv_data = malloc(sizeof(CSVData));
    csv_data->num_rows = num_rows;
    csv_data->num_columns = num_columns;
    csv_data->data = row_data;

    fclose(fp);

    return csv_data;
}

int count_columns(const char *line) {
    int count = 0;
    while (*line!= '\0') {
        if (*line == ',') {
            count++;
        }
        line++;
    }
    return count + 1;
}

void free_csv_data(CSVData *csv_data) {
    int i;
    if (csv_data == NULL) {
        return;
    }
    for (i = 0; i < csv_data->num_rows; i++) {
        free(csv_data->data[i]);
    }
    free(csv_data->data);
    free(csv_data);
}

void print_csv_data(CSVData *csv_data) {
    int i, j;
    for (i = 0; i < csv_data->num_rows; i++) {
        for (j = 0; j < csv_data->num_columns; j++) {
            printf("%s ", csv_data->data[i][j]);
        }
        printf("\n");
    }
}

int main(int argc, char *argv[]) {
    CSVData *csv_data = read_csv(argv[1]);
    if (csv_data == NULL) {
        return 1;
    }
    print_csv_data(csv_data);
    free_csv_data(csv_data);
    return 0;
}