//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_ROWS 1000
#define MAX_COLUMNS 10
#define MAX_UNIQUE_VALUES 100

void trim_newline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

void process_data(char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    char *rows[MAX_ROWS][MAX_COLUMNS];
    int row_count = 0;
    int column_count = 0;
    double sum = 0.0;
    int count = 0;

    // Read CSV
    while (fgets(line, sizeof(line), file) && row_count < MAX_ROWS) {
        trim_newline(line);
        char *token = strtok(line, ",");
        column_count = 0;

        while (token && column_count < MAX_COLUMNS) {
            rows[row_count][column_count] = strdup(token);
            if (row_count > 0) { // skip header row
                if (column_count == 1) { // Assume we want the second column for average
                    sum += atof(token);
                    count++;
                }
            }
            token = strtok(NULL, ",");
            column_count++;
        }
        row_count++;
    }
    fclose(file);

    // Calculate average
    if (count > 0) {
        printf("Average of column 2: %.2f\n", sum / count);
    } else {
        printf("No data to calculate average.\n");
    }

    // Count unique values in another column (first column)
    int unique_count = 0;
    char *unique_values[MAX_UNIQUE_VALUES];
    int occurrences[MAX_UNIQUE_VALUES] = {0};

    for (int i = 1; i < row_count; i++) {
        int found = 0;
        for (int j = 0; j < unique_count; j++) {
            if (strcmp(rows[i][0], unique_values[j]) == 0) {
                occurrences[j]++;
                found = 1;
                break;
            }
        }
        if (!found && unique_count < MAX_UNIQUE_VALUES) {
            unique_values[unique_count] = strdup(rows[i][0]);
            occurrences[unique_count] = 1;
            unique_count++;
        }
    }

    // Print unique values and their counts
    printf("\nUnique values in column 1 and their counts:\n");
    for (int i = 0; i < unique_count; i++) {
        printf("%s: %d\n", unique_values[i], occurrences[i]);
        free(unique_values[i]);
    }

    // Free memory for rows
    for (int i = 0; i < row_count; i++) {
        for (int j = 0; j < MAX_COLUMNS; j++) {
            if (rows[i][j] != NULL) {
                free(rows[i][j]);
            }
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    process_data(argv[1]);

    return 0;
}