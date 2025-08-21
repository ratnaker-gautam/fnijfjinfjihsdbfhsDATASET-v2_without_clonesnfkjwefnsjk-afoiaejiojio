//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to read CSV file and return a 2D array of strings
int **readCSV(FILE *fp, int rows, int cols) {
    char **data = malloc(rows * sizeof(char *));
    for (int i = 0; i < rows; i++) {
        data[i] = malloc(cols * sizeof(char));
    }
    int **result = malloc(rows * sizeof(int *));
    for (int i = 0; i < rows; i++) {
        result[i] = malloc(cols * sizeof(int));
    }
    int row = 0, col = 0;
    while (fscanf(fp, "%s", data[row])!= EOF) {
        for (int i = 0; i < strlen(data[row]); i++) {
            result[row][col] = data[row][i] - '0';
            col++;
        }
        col = 0;
        row++;
    }
    return result;
}

// Function to print 2D array of integers
void printArray(int rows, int cols, int **arr) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", arr[i][j]);
        }
        printf("\n");
    }
}

// Main function to read CSV file and print its contents
int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <filename> <rows columns>\n", argv[0]);
        return 1;
    }
    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }
    int rows = atoi(argv[2]);
    int cols = strlen(fgets(NULL, 0, fp)) / rows;
    int **arr = readCSV(fp, rows, cols);
    fclose(fp);
    printArray(rows, cols, arr);
    for (int i = 0; i < rows; i++) {
        free(arr[i]);
    }
    free(arr);
    return 0;
}