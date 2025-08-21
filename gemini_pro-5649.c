//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char **data;
    int num_rows;
    int num_cols;
} csv_table;

csv_table *read_csv(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return NULL;
    }

    char line[1024];
    int num_rows = 0;
    int num_cols = 0;
    while (fgets(line, sizeof(line), fp)) {
        num_rows++;
        char *token = strtok(line, ",");
        while (token != NULL) {
            num_cols++;
            token = strtok(NULL, ",");
        }
    }

    fseek(fp, 0, SEEK_SET);

    csv_table *table = malloc(sizeof(csv_table));
    table->data = malloc(sizeof(char *) * num_rows);
    table->num_rows = num_rows;
    table->num_cols = num_cols;

    int row = 0;
    while (fgets(line, sizeof(line), fp)) {
        char *token = strtok(line, ",");
        int col = 0;
        while (token != NULL) {
            table->data[row][col] = strdup(token);
            col++;
            token = strtok(NULL, ",");
        }
        row++;
    }

    fclose(fp);

    return table;
}

void free_csv_table(csv_table *table) {
    for (int i = 0; i < table->num_rows; i++) {
        for (int j = 0; j < table->num_cols; j++) {
            free(table->data[i][j]);
        }
        free(table->data[i]);
    }
    free(table->data);
    free(table);
}

int main() {
    csv_table *table = read_csv("data.csv");
    if (table == NULL) {
        printf("Error reading CSV file.\n");
        return EXIT_FAILURE;
    }

    for (int i = 0; i < table->num_rows; i++) {
        for (int j = 0; j < table->num_cols; j++) {
            printf("%s ", table->data[i][j]);
        }
        printf("\n");
    }

    free_csv_table(table);

    return EXIT_SUCCESS;
}