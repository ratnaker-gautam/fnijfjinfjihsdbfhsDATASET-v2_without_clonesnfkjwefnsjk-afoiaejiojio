//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a struct to hold the CSV data
typedef struct {
    char *filename;
    FILE *fp;
    int num_rows;
    int num_cols;
    char **data;
} CSV;

// Function to read the CSV file and store the data in the CSV struct
CSV *read_csv(char *filename) {
    CSV *csv = (CSV *) malloc(sizeof(CSV));
    csv->filename = filename;
    csv->fp = fopen(filename, "r");
    if (csv->fp == NULL) {
        printf("Error: Could not open file %s\n", filename);
        exit(1);
    }
    csv->num_rows = 0;
    csv->num_cols = 0;
    csv->data = NULL;

    // Read the first line to determine the number of columns
    char line[1024];
    fgets(line, sizeof(line), csv->fp);
    char *token = strtok(line, ",");
    while (token!= NULL) {
        csv->num_cols++;
        token = strtok(NULL, ",");
    }
    rewind(csv->fp);

    // Allocate memory for the data array
    csv->data = (char **) malloc(csv->num_cols * sizeof(char *));
    for (int i = 0; i < csv->num_cols; i++) {
        csv->data[i] = (char *) malloc(1024 * sizeof(char));
    }

    // Read the data into the data array
    while (fgets(line, sizeof(line), csv->fp)!= NULL) {
        csv->num_rows++;
        token = strtok(line, ",");
        for (int i = 0; i < csv->num_cols; i++) {
            strcpy(csv->data[i], token);
            token = strtok(NULL, ",");
        }
    }
    fclose(csv->fp);
    return csv;
}

// Function to print the CSV data
void print_csv(CSV *csv) {
    for (int i = 0; i < csv->num_rows; i++) {
        for (int j = 0; j < csv->num_cols; j++) {
            printf("%s\t", csv->data[j]);
        }
        printf("\n");
    }
}

// Function to free the memory allocated for the CSV struct and data array
void free_csv(CSV *csv) {
    for (int i = 0; i < csv->num_cols; i++) {
        free(csv->data[i]);
    }
    free(csv->data);
    free(csv);
}

int main() {
    CSV *csv = read_csv("example.csv");
    print_csv(csv);
    free_csv(csv);
    return 0;
}