//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    char **data;
    size_t num_rows;
    size_t num_cols;
} csv_data;

csv_data *csv_read(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        return NULL;
    }

    csv_data *data = malloc(sizeof(csv_data));
    if (!data) {
        fclose(file);
        return NULL;
    }

    data->num_rows = 0;
    data->num_cols = 0;
    data->data = NULL;

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)) {
        // Remove trailing newline character
        line[strlen(line) - 1] = '\0';

        // Split line into tokens
        char *token = strtok(line, ",");
        size_t num_tokens = 0;
        while (token) {
            num_tokens++;
            token = strtok(NULL, ",");
        }

        // Resize data array if necessary
        if (data->num_rows == 0) {
            data->num_cols = num_tokens;
            data->data = malloc(sizeof(char *) * num_tokens);
        } else if (num_tokens != data->num_cols) {
            fprintf(stderr, "Error: Inconsistent number of columns in CSV file\n");
            csv_free(data);
            fclose(file);
            return NULL;
        }

        // Copy tokens into data array
        token = strtok(line, ",");
        for (size_t i = 0; i < num_tokens; i++) {
            data->data[i] = malloc(strlen(token) + 1);
            strcpy(data->data[i], token);
            token = strtok(NULL, ",");
        }

        data->num_rows++;
    }

    fclose(file);
    return data;
}

void csv_free(csv_data *data) {
    if (!data) {
        return;
    }

    for (size_t i = 0; i < data->num_rows; i++) {
        for (size_t j = 0; j < data->num_cols; j++) {
            free(data->data[i][j]);
        }
        free(data->data[i]);
    }
    free(data->data);
    free(data);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    csv_data *data = csv_read(argv[1]);
    if (!data) {
        fprintf(stderr, "Error: Could not read CSV file\n");
        return EXIT_FAILURE;
    }

    // Print CSV data
    for (size_t i = 0; i < data->num_rows; i++) {
        for (size_t j = 0; j < data->num_cols; j++) {
            printf("%s", data->data[i][j]);
            if (j < data->num_cols - 1) {
                printf(",");
            }
        }
        printf("\n");
    }

    csv_free(data);
    return EXIT_SUCCESS;
}