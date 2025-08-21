//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    char **data;
    int num_rows;
    int num_cols;
} csv_data;

csv_data *read_csv(char *filename) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char *token;
    csv_data *data;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        return NULL;
    }

    data = malloc(sizeof(csv_data));
    if (data == NULL) {
        fclose(fp);
        return NULL;
    }

    data->num_rows = 0;
    data->num_cols = 0;
    data->data = NULL;

    while (fgets(line, MAX_LINE_LENGTH, fp) != NULL) {
        token = strtok(line, ",");
        while (token != NULL) {
            data->num_cols++;
            token = strtok(NULL, ",");
        }
    }

    data->data = malloc(sizeof(char *) * data->num_rows);
    for (int i = 0; i < data->num_rows; i++) {
        data->data[i] = malloc(sizeof(char) * MAX_LINE_LENGTH);
    }

    rewind(fp);

    while (fgets(line, MAX_LINE_LENGTH, fp) != NULL) {
        token = strtok(line, ",");
        for (int i = 0; i < data->num_cols; i++) {
            strcpy(data->data[data->num_rows][i], token);
            token = strtok(NULL, ",");
        }
    }

    fclose(fp);

    return data;
}

void free_csv_data(csv_data *data) {
    for (int i = 0; i < data->num_rows; i++) {
        free(data->data[i]);
    }
    free(data->data);
    free(data);
}

int main(int argc, char *argv[]) {
    csv_data *data;

    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    data = read_csv(argv[1]);
    if (data == NULL) {
        printf("Error reading CSV file.\n");
        return 1;
    }

    for (int i = 0; i < data->num_rows; i++) {
        for (int j = 0; j < data->num_cols; j++) {
            printf("%s ", data->data[i][j]);
        }
        printf("\n");
    }

    free_csv_data(data);

    return 0;
}