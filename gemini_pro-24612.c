//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLUMNS 100
#define MAX_LINE_LENGTH 1024

typedef struct {
    char *data;
    size_t length;
} CSV_CELL;

typedef struct {
    CSV_CELL cells[MAX_COLUMNS];
    size_t count;
} CSV_ROW;

typedef struct {
    CSV_ROW rows[MAX_LINE_LENGTH];
    size_t count;
} CSV_TABLE;

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("fopen");
        return 1;
    }

    CSV_TABLE table;
    table.count = 0;

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
        // Remove trailing newline
        line[strcspn(line, "\n")] = '\0';

        CSV_ROW row;
        row.count = 0;

        char *token = strtok(line, ",");
        while (token != NULL) {
            // Allocate memory for the cell data
            row.cells[row.count].data = malloc(strlen(token) + 1);
            if (row.cells[row.count].data == NULL) {
                perror("malloc");
                return 1;
            }

            // Copy the token into the cell data
            strcpy(row.cells[row.count].data, token);
            row.cells[row.count].length = strlen(token);

            row.count++;

            token = strtok(NULL, ",");
        }

        // Add the row to the table
        table.rows[table.count] = row;
        table.count++;
    }

    fclose(file);

    // Print the table
    for (size_t i = 0; i < table.count; i++) {
        for (size_t j = 0; j < table.rows[i].count; j++) {
            printf("%s,", table.rows[i].cells[j].data);
        }
        printf("\n");
    }

    // Free the table memory
    for (size_t i = 0; i < table.count; i++) {
        for (size_t j = 0; j < table.rows[i].count; j++) {
            free(table.rows[i].cells[j].data);
        }
    }

    return 0;
}