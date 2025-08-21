//MISTRAL-7B DATASET v1.0 Category: Building a CSV Reader ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_COLUMNS 256
#define MAX_NUM_ROWS 65536

typedef struct {
    char *data;
    size_t size;
} column_t;

typedef struct {
    column_t *columns;
    size_t num_columns;
    size_t num_rows;
    size_t current_row;
} csv_table_t;

void read_csv_file(FILE *file, csv_table_t *table) {
    char line[MAX_LINE_LENGTH];
    char *token = NULL;
    size_t column_index = 0;

    table->num_rows = 0;

    while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
        size_t num_columns = 0;
        char *column_data = strtok(line, ",");

        if (table->columns == NULL) {
            table->columns = malloc(MAX_NUM_COLUMNS * sizeof(column_t));
            table->num_columns = 0;

            while (column_data != NULL) {
                table->columns[table->num_columns].data = column_data;
                table->columns[table->num_columns].size = strlen(column_data) + 1;
                num_columns++;
                column_data = strtok(NULL, ",");
            }

            table->num_columns = num_columns;
            table->num_rows++;
        } else {
            if (num_columns > table->num_columns) {
                table->columns = realloc(table->columns, (num_columns + 1) * sizeof(column_t));

                column_data = strtok(NULL, ",");
                table->columns[table->num_columns].data = column_data;
                table->columns[table->num_columns].size = strlen(column_data) + 1;
                table->num_columns++;
                table->num_rows++;
            }

            size_t current_column_size = table->columns[column_index].size;
            table->columns[column_index].data = realloc(table->columns[column_index].data, current_column_size + strlen(column_data) + 1);

            strcat(table->columns[column_index].data, column_data);
            column_index++;
        }
    }
}

void print_csv_table(csv_table_t table) {
    for (size_t i = 0; i < table.num_columns; i++) {
        printf("%s\t", table.columns[i].data);
    }

    printf("\n");

    for (size_t i = 0; i < table.num_rows; i++) {
        for (size_t j = 0; j < table.num_columns; j++) {
            printf("%s\t", table.columns[j].data + table.columns[j].size - (strlen(table.columns[j].data) - strlen(strchr(table.columns[j].data, '\n'))));
        }

        printf("\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <csv_file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");

    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    csv_table_t table;
    memset(&table, 0, sizeof(csv_table_t));

    read_csv_file(file, &table);
    print_csv_table(table);

    for (size_t i = 0; i < table.num_columns; i++) {
        free(table.columns[i].data);
    }

    free(table.columns);

    fclose(file);

    return 0;
}