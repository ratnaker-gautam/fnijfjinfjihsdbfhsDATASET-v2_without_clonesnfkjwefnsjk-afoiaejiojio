//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char **data;
    int rows;
    int cols;
} csv_data;

csv_data *read_csv(const char *filename) {
    // Open the file
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        return NULL;
    }

    // Read the first line to get the number of columns
    char line[1024];
    if (fgets(line, sizeof(line), fp) == NULL) {
        fprintf(stderr, "Error reading first line of file: %s\n", filename);
        fclose(fp);
        return NULL;
    }

    int cols = 0;
    char *token = strtok(line, ",");
    while (token != NULL) {
        cols++;
        token = strtok(NULL, ",");
    }

    // Allocate memory for the data
    csv_data *data = malloc(sizeof(csv_data));
    if (data == NULL) {
        fprintf(stderr, "Error allocating memory for CSV data\n");
        fclose(fp);
        return NULL;
    }

    data->rows = 0;
    data->cols = cols;
    data->data = malloc(sizeof(char *) * cols);
    if (data->data == NULL) {
        fprintf(stderr, "Error allocating memory for CSV data\n");
        free(data);
        fclose(fp);
        return NULL;
    }

    // Read the rest of the lines and store the data
    while (fgets(line, sizeof(line), fp) != NULL) {
        token = strtok(line, ",");
        int i = 0;
        while (token != NULL) {
            data->data[i] = malloc(strlen(token) + 1);
            if (data->data[i] == NULL) {
                fprintf(stderr, "Error allocating memory for CSV data\n");
                free(data->data);
                free(data);
                fclose(fp);
                return NULL;
            }

            strcpy(data->data[i], token);
            i++;
            token = strtok(NULL, ",");
        }

        data->rows++;
    }

    // Close the file
    fclose(fp);

    return data;
}

void free_csv_data(csv_data *data) {
    // Free the data
    for (int i = 0; i < data->rows; i++) {
        for (int j = 0; j < data->cols; j++) {
            free(data->data[i][j]);
        }
    }

    free(data->data);
    free(data);
}

int main(int argc, char **argv) {
    // Check if the user has provided a filename
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Read the CSV file
    csv_data *data = read_csv(argv[1]);
    if (data == NULL) {
        return EXIT_FAILURE;
    }

    // Print the CSV data
    for (int i = 0; i < data->rows; i++) {
        for (int j = 0; j < data->cols; j++) {
            printf("%s,", data->data[i][j]);
        }

        printf("\n");
    }

    // Free the CSV data
    free_csv_data(data);

    return EXIT_SUCCESS;
}