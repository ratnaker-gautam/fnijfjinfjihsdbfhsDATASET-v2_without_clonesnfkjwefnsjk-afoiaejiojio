//Falcon-180B DATASET v1.0 Category: Data mining ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 1000
#define MAX_COLS 1000
#define MAX_VALS 1000000

typedef struct {
    int row;
    int col;
    int val;
} cell_t;

int main() {
    int i, j, k;
    FILE *fp;
    char filename[100];
    cell_t data[MAX_ROWS][MAX_COLS];
    int num_rows, num_cols;
    int total_vals = 0;

    srand(time(NULL));

    // generate random data
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            data[i][j].row = i;
            data[i][j].col = j;
            data[i][j].val = rand() % MAX_VALS;
            total_vals += data[i][j].val;
        }
    }

    // write data to file
    sprintf(filename, "data.csv");
    fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            fprintf(fp, "%d,%d,%d\n", data[i][j].row, data[i][j].col, data[i][j].val);
        }
    }
    fclose(fp);

    // read data from file
    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }
    fscanf(fp, "%d %d", &num_rows, &num_cols);
    for (i = 0; i < num_rows; i++) {
        for (j = 0; j < num_cols; j++) {
            fscanf(fp, "%d %d %d", &data[i][j].row, &data[i][j].col, &data[i][j].val);
        }
    }
    fclose(fp);

    // print summary statistics
    printf("Total number of values: %d\n", total_vals);
    printf("Average value: %d\n", total_vals / (MAX_ROWS * MAX_COLS));

    return 0;
}