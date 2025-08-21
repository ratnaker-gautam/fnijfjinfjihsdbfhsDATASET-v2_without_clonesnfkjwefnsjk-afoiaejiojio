//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char **data;
    int num_rows;
    int num_cols;
} csv_table;

csv_table *csv_read(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return NULL;
    }

    char line[1024];
    int num_rows = 0;
    int num_cols = 0;

    while (fgets(line, sizeof(line), fp)) {
        num_rows++;

        // Count the number of columns in the current line.
        char *p = line;
        while (*p != '\n' && *p != '\0') {
            if (*p == ',') {
                num_cols++;
            }
            p++;
        }
        if (*p == '\n') {
            num_cols++;
        }
    }

    // Allocate memory for the CSV table.
    csv_table *table = malloc(sizeof(csv_table));
    if (table == NULL) {
        fclose(fp);
        return NULL;
    }

    table->data = malloc(sizeof(char *) * num_rows);
    if (table->data == NULL) {
        free(table);
        fclose(fp);
        return NULL;
    }

    // Read the data from the CSV file.
    rewind(fp);
    int row_index = 0;
    while (fgets(line, sizeof(line), fp)) {
        // Allocate memory for the current row.
        table->data[row_index] = malloc(sizeof(char) * (num_cols + 1));
        if (table->data[row_index] == NULL) {
            for (int i = 0; i < row_index; i++) {
                free(table->data[i]);
            }
            free(table->data);
            free(table);
            fclose(fp);
            return NULL;
        }

        // Copy the data from the current line into the CSV table.
        char *p = line;
        int col_index = 0;
        while (*p != '\n' && *p != '\0') {
            if (*p == ',') {
                table->data[row_index][col_index] = '\0';
                col_index++;
            } else {
                table->data[row_index][col_index] = *p;
            }
            p++;
        }
        table->data[row_index][col_index] = '\0';

        row_index++;
    }

    // Close the CSV file.
    fclose(fp);

    // Set the number of rows and columns in the CSV table.
    table->num_rows = num_rows;
    table->num_cols = num_cols;

    return table;
}

void csv_free(csv_table *table) {
    for (int i = 0; i < table->num_rows; i++) {
        free(table->data[i]);
    }
    free(table->data);
    free(table);
}

int main() {
    // Read the CSV file.
    csv_table *table = csv_read("data.csv");
    if (table == NULL) {
        printf("Error: could not read CSV file.\n");
        return EXIT_FAILURE;
    }

    // Print the CSV table.
    for (int i = 0; i < table->num_rows; i++) {
        for (int j = 0; j < table->num_cols; j++) {
            printf("%s ", table->data[i][j]);
        }
        printf("\n");
    }

    // Free the CSV table.
    csv_free(table);

    return EXIT_SUCCESS;
}