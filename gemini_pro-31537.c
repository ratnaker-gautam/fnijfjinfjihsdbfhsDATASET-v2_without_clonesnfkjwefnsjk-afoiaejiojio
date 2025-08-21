//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLUMNS 100
#define MAX_ROWS 1000

int main() {
    // Open the CSV file
    FILE *fp = fopen("data.csv", "r");
    if (fp == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Read the header line
    char line[1024];
    if (fgets(line, sizeof(line), fp) == NULL) {
        perror("Error reading header line");
        fclose(fp);
        return EXIT_FAILURE;
    }

    // Parse the header line to get the column names
    char *columns[MAX_COLUMNS];
    int num_columns = 0;
    char *token = strtok(line, ",");
    while (token != NULL) {
        columns[num_columns++] = token;
        token = strtok(NULL, ",");
    }

    // Read the data lines
    char rows[MAX_ROWS][MAX_COLUMNS][1024];
    int num_rows = 0;
    while (fgets(line, sizeof(line), fp) != NULL) {
        // Parse the data line to get the values
        int row_index = num_rows++;
        int col_index = 0;
        token = strtok(line, ",");
        while (token != NULL) {
            strcpy(rows[row_index][col_index++], token);
            token = strtok(NULL, ",");
        }
    }

    // Close the CSV file
    fclose(fp);

    // Print the data
    for (int i = 0; i < num_rows; i++) {
        for (int j = 0; j < num_columns; j++) {
            printf("%s,", rows[i][j]);
        }
        printf("\n");
    }

    return EXIT_SUCCESS;
}