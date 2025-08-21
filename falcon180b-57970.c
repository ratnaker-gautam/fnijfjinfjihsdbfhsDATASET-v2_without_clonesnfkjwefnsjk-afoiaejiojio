//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROW_SIZE 1024
#define MAX_COL_SIZE 1024

/* Structure to hold data from CSV file */
struct csv_data {
    int row;
    int col;
    char *value;
};

int main() {
    FILE *fp;
    char line[MAX_ROW_SIZE];
    struct csv_data data;
    int row = 0;
    int col = 0;

    /* Open CSV file */
    fp = fopen("example.csv", "r");
    if (fp == NULL) {
        printf("Error opening CSV file.\n");
        exit(1);
    }

    /* Read header row */
    fgets(line, MAX_ROW_SIZE, fp);
    data.row = 0;
    data.col = 0;
    data.value = strdup(line);
    printf("Header row:\n%s\n", data.value);

    /* Read data rows */
    while (fgets(line, MAX_ROW_SIZE, fp)) {
        row++;
        col = 0;
        data.row = row;

        /* Parse line into cells */
        char *token = strtok(line, ",");
        while (token!= NULL) {
            col++;
            data.col = col;
            data.value = strdup(token);
            printf("Row %d, Column %d: %s\n", data.row, data.col, data.value);
            token = strtok(NULL, ",");
        }
    }

    /* Close CSV file */
    fclose(fp);

    return 0;
}