//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to hold a CSV row
typedef struct csv_row {
    char **data;
    size_t num_fields;
} csv_row;

// Structure to hold a CSV file
typedef struct csv_file {
    csv_row *rows;
    size_t num_rows;
} csv_file;

// Function to read a CSV file
csv_file *read_csv(FILE *fp) {
    csv_file *csv = malloc(sizeof(csv_file));
    if (!csv) {
        return NULL;
    }

    csv->rows = NULL;
    csv->num_rows = 0;

    char line[1024];
    while (fgets(line, sizeof(line), fp)) {
        csv_row row;
        row.data = NULL;
        row.num_fields = 0;

        char *field = strtok(line, ",");
        while (field) {
            row.data = realloc(row.data, (row.num_fields + 1) * sizeof(char *));
            if (!row.data) {
                free_csv(csv);
                return NULL;
            }

            row.data[row.num_fields++] = strdup(field);

            field = strtok(NULL, ",");
        }

        csv->rows = realloc(csv->rows, (csv->num_rows + 1) * sizeof(csv_row));
        if (!csv->rows) {
            free_csv(csv);
            return NULL;
        }

        csv->rows[csv->num_rows++] = row;
    }

    return csv;
}

// Function to free a CSV file
void free_csv(csv_file *csv) {
    if (!csv) {
        return;
    }

    for (size_t i = 0; i < csv->num_rows; i++) {
        for (size_t j = 0; j < csv->rows[i].num_fields; j++) {
            free(csv->rows[i].data[j]);
        }

        free(csv->rows[i].data);
    }

    free(csv->rows);
    free(csv);
}

// Function to print a CSV file
void print_csv(csv_file *csv) {
    if (!csv) {
        return;
    }

    for (size_t i = 0; i < csv->num_rows; i++) {
        for (size_t j = 0; j < csv->rows[i].num_fields; j++) {
            printf("%s", csv->rows[i].data[j]);

            if (j < csv->rows[i].num_fields - 1) {
                printf(",");
            }
        }

        printf("\n");
    }
}

// Main function
int main() {
    FILE *fp = fopen("data.csv", "r");
    if (!fp) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    csv_file *csv = read_csv(fp);
    if (!csv) {
        perror("read_csv");
        return EXIT_FAILURE;
    }

    fclose(fp);

    print_csv(csv);

    free_csv(csv);

    return EXIT_SUCCESS;
}