//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_COLUMNS 100

void trim_newline(char *str) {
    size_t length = strlen(str);
    if (length > 0 && str[length - 1] == '\n') {
        str[length - 1] = '\0';
    }
}

void parse_csv_line(const char *line, char columns[MAX_COLUMNS][MAX_LINE_LENGTH], int *column_count) {
    char *token;
    char *line_copy = strdup(line); // Duplicate line to avoid modifying original
    token = strtok(line_copy, ",");
    *column_count = 0;

    while (token != NULL && *column_count < MAX_COLUMNS) {
        strncpy(columns[*column_count], token, MAX_LINE_LENGTH);
        columns[*column_count][MAX_LINE_LENGTH - 1] = '\0'; // Ensure null termination
        (*column_count)++;
        token = strtok(NULL, ",");
    }

    free(line_copy); // Free the duplicate line
}

void read_csv_file(const char *file_name) {
    FILE *file = fopen(file_name, "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    char columns[MAX_COLUMNS][MAX_LINE_LENGTH];
    int column_count;

    while (fgets(line, sizeof(line), file)) {
        trim_newline(line);
        parse_csv_line(line, columns, &column_count);

        for (int i = 0; i < column_count; i++) {
            printf("Column %d: %s\n", i + 1, columns[i]);
        }
        printf("\n");
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <csv-file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    read_csv_file(argv[1]);

    return EXIT_SUCCESS;
}