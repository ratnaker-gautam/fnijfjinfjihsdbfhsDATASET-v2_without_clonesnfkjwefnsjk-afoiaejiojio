//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
    size_t len;
} csv_field;

typedef struct {
    csv_field *fields;
    size_t num_fields;
} csv_row;

typedef struct {
    csv_row *rows;
    size_t num_rows;
} csv_table;

csv_table *csv_read(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        return NULL;
    }

    csv_table *table = malloc(sizeof(csv_table));
    if (!table) {
        fclose(fp);
        return NULL;
    }

    table->rows = NULL;
    table->num_rows = 0;

    char line[1024];
    while (fgets(line, sizeof(line), fp)) {
        size_t len = strlen(line);
        if (line[len - 1] == '\n') {
            line[len - 1] = '\0';
        }

        csv_row *row = malloc(sizeof(csv_row));
        if (!row) {
            csv_free(table);
            fclose(fp);
            return NULL;
        }

        row->fields = NULL;
        row->num_fields = 0;

        char *field = strtok(line, ",");
        while (field) {
            size_t len = strlen(field);
            if (field[0] == '"' && field[len - 1] == '"') {
                field[len - 1] = '\0';
                field++;
            }

            csv_field *field_struct = malloc(sizeof(csv_field));
            if (!field_struct) {
                csv_free_row(row);
                csv_free(table);
                fclose(fp);
                return NULL;
            }

            field_struct->data = field;
            field_struct->len = len;

            row->fields = realloc(row->fields, (row->num_fields + 1) * sizeof(csv_field));
            if (!row->fields) {
                csv_free_field(field_struct);
                csv_free_row(row);
                csv_free(table);
                fclose(fp);
                return NULL;
            }

            row->fields[row->num_fields++] = *field_struct;

            field = strtok(NULL, ",");
        }

        table->rows = realloc(table->rows, (table->num_rows + 1) * sizeof(csv_row));
        if (!table->rows) {
            csv_free_row(row);
            csv_free(table);
            fclose(fp);
            return NULL;
        }

        table->rows[table->num_rows++] = *row;
    }

    fclose(fp);
    return table;
}

void csv_free(csv_table *table) {
    if (!table) {
        return;
    }

    for (size_t i = 0; i < table->num_rows; i++) {
        csv_free_row(&table->rows[i]);
    }

    free(table->rows);
    free(table);
}

void csv_free_row(csv_row *row) {
    if (!row) {
        return;
    }

    for (size_t i = 0; i < row->num_fields; i++) {
        csv_free_field(&row->fields[i]);
    }

    free(row->fields);
    free(row);
}

void csv_free_field(csv_field *field) {
    if (!field) {
        return;
    }

    free(field->data);
    free(field);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    csv_table *table = csv_read(argv[1]);
    if (!table) {
        fprintf(stderr, "Error reading CSV file.\n");
        return EXIT_FAILURE;
    }

    for (size_t i = 0; i < table->num_rows; i++) {
        csv_row *row = &table->rows[i];
        for (size_t j = 0; j < row->num_fields; j++) {
            csv_field *field = &row->fields[j];
            printf("%s", field->data);
            if (j < row->num_fields - 1) {
                printf(",");
            }
        }
        printf("\n");
    }

    csv_free(table);
    return EXIT_SUCCESS;
}