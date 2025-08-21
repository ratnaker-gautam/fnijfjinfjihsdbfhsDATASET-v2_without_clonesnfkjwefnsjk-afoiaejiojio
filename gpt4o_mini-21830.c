//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_COLUMNS 10

void parse_csv_line(char *line, char *columns[], int *column_count) {
    char *token;
    *column_count = 0;

    token = strtok(line, ",");
    while (token != NULL && *column_count < MAX_COLUMNS) {
        columns[*column_count] = strdup(token);
        token = strtok(NULL, ",");
        (*column_count)++;
    }
}

void free_columns(char *columns[], int column_count) {
    for (int i = 0; i < column_count; i++) {
        free(columns[i]);
    }
}

void read_csv(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    char *columns[MAX_COLUMNS];
    int column_count;
    int line_number = 0;

    while (fgets(line, sizeof(line), file) != NULL) {
        line_number++;
        // Remove newline character
        line[strcspn(line, "\n")] = 0;

        parse_csv_line(line, columns, &column_count);

        if (line_number == 1) {
            printf("Headers:\n");
        } else {
            printf("\nRow %d:\n", line_number - 1);
        }

        for (int i = 0; i < column_count; i++) {
            printf("Column %d: %s\n", i + 1, columns[i]);
        }

        free_columns(columns, column_count);
    }

    fclose(file);
}

int main() {
    const char *filename = "data.csv";
    printf("Reading CSV file: %s\n", filename);
    read_csv(filename);
    printf("Finished reading the CSV file.\n");
    return 0;
}