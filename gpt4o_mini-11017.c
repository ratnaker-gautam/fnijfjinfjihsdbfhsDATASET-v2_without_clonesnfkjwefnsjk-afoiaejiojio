//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_COLUMNS 100

void free_memory(char **data, int rows) {
    for (int i = 0; i < rows; i++) {
        free(data[i]);
    }
    free(data);
}

char **read_csv(const char *filename, int *num_rows, int *num_cols) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file %s for reading.\n", filename);
        return NULL;
    }

    char **data = malloc(MAX_COLUMNS * sizeof(char *));
    if (data == NULL) {
        fprintf(stderr, "Error: Memory allocation failed.\n");
        fclose(file);
        return NULL;
    }

    char line[MAX_LINE_LENGTH];
    *num_rows = 0;

    while (fgets(line, sizeof(line), file)) {
        if (*num_rows >= MAX_COLUMNS) {
            fprintf(stderr, "Warning: Maximum row limit reached. Additional lines will be ignored.\n");
            break;
        }

        char *line_copy = malloc(strlen(line) + 1);
        if (line_copy == NULL) {
            fprintf(stderr, "Error: Memory allocation failed.\n");
            free_memory(data, *num_rows);
            fclose(file);
            return NULL;
        }
        strcpy(line_copy, line);
        data[*num_rows] = line_copy;
        (*num_rows)++;
    }

    fclose(file);

    // Determine the number of columns from the first row
    *num_cols = 0;
    if (*num_rows > 0) {
        char *token = strtok(data[0], ",");
        while (token != NULL) {
            (*num_cols)++;
            token = strtok(NULL, ",");
        }
    }

    return data;
}

void print_csv(char **data, int num_rows, int num_cols) {
    printf("CSV Content:\n");
    for (int i = 0; i < num_rows; i++) {
        char *line = data[i];
        char *token = strtok(line, ",");
        for (int j = 0; j < num_cols; j++) {
            if (token != NULL) {
                printf("%s", token);
                token = strtok(NULL, ",");
            }
            if (j < num_cols - 1) {
                printf(", ");
            }
        }
        printf("\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <csv_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int num_rows = 0;
    int num_cols = 0;

    char **csv_data = read_csv(argv[1], &num_rows, &num_cols);
    if (csv_data != NULL) {
        print_csv(csv_data, num_rows, num_cols);
        free_memory(csv_data, num_rows);
    }

    return EXIT_SUCCESS;
}