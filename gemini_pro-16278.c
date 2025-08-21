//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
    size_t len;
} csv_field;

typedef struct {
    csv_field *fields;
    size_t nfields;
} csv_row;

typedef struct {
    csv_row *rows;
    size_t nrows;
} csv_table;

csv_table *csv_read(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return NULL;
    }

    csv_table *table = malloc(sizeof(csv_table));
    if (table == NULL) {
        fclose(fp);
        return NULL;
    }

    table->nrows = 0;
    table->rows = NULL;

    char line[1024];
    while (fgets(line, sizeof(line), fp) != NULL) {
        csv_row *row = malloc(sizeof(csv_row));
        if (row == NULL) {
            csv_free(table);
            fclose(fp);
            return NULL;
        }

        row->nfields = 0;
        row->fields = NULL;

        char *p = line;
        while (*p != '\0') {
            char *start = p;
            while (*p != ',' && *p != '\0') {
                p++;
            }
            if (*p == '\0') {
                break;
            }

            csv_field *field = malloc(sizeof(csv_field));
            if (field == NULL) {
                csv_free(table);
                csv_free(row);
                fclose(fp);
                return NULL;
            }

            field->len = p - start;
            field->data = malloc(field->len + 1);
            if (field->data == NULL) {
                csv_free(table);
                csv_free(row);
                free(field);
                fclose(fp);
                return NULL;
            }

            memcpy(field->data, start, field->len);
            field->data[field->len] = '\0';

            row->fields = realloc(row->fields, (row->nfields + 1) * sizeof(csv_field));
            if (row->fields == NULL) {
                csv_free(table);
                csv_free(row);
                free(field);
                fclose(fp);
                return NULL;
            }

            row->fields[row->nfields] = *field;
            row->nfields++;

            p++;
        }

        table->rows = realloc(table->rows, (table->nrows + 1) * sizeof(csv_row));
        if (table->rows == NULL) {
            csv_free(table);
            csv_free(row);
            fclose(fp);
            return NULL;
        }

        table->rows[table->nrows] = *row;
        table->nrows++;
    }

    fclose(fp);

    return table;
}

void csv_free(csv_table *table) {
    if (table == NULL) {
        return;
    }

    for (size_t i = 0; i < table->nrows; i++) {
        csv_row *row = &table->rows[i];
        for (size_t j = 0; j < row->nfields; j++) {
            csv_field *field = &row->fields[j];
            free(field->data);
        }
        free(row->fields);
    }

    free(table->rows);
    free(table);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    csv_table *table = csv_read(argv[1]);
    if (table == NULL) {
        printf("Error: could not read CSV file '%s'\n", argv[1]);
        return 1;
    }

    for (size_t i = 0; i < table->nrows; i++) {
        csv_row *row = &table->rows[i];
        for (size_t j = 0; j < row->nfields; j++) {
            csv_field *field = &row->fields[j];
            printf("%s", field->data);
            if (j < row->nfields - 1) {
                printf(",");
            }
        }
        printf("\n");
    }

    csv_free(table);

    return 0;
}