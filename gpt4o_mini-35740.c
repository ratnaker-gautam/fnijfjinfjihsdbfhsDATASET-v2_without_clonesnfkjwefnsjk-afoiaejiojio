//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 100
#define MAX_COLUMNS 10
#define MAX_LINE_LENGTH 256

void trim_whitespace(char *str) {
    char *end;

    // Trim leading space
    while (*str == ' ' || *str == '\t') str++;
    // Trim trailing space
    end = str + strlen(str) - 1;
    while (end > str && (*end == ' ' || *end == '\t')) end--;
    end[1] = '\0'; // Null terminate string after trimming
}

void parse_csv_line(char *line, char data[MAX_COLUMNS][MAX_LINE_LENGTH], int *column_count) {
    char *token;
    *column_count = 0; // Reset column count

    token = strtok(line, ",");
    while (token != NULL) {
        trim_whitespace(token);
        strncpy(data[*column_count], token, MAX_LINE_LENGTH - 1);
        data[*column_count][MAX_LINE_LENGTH - 1] = '\0'; // Ensure null termination
        (*column_count)++;
        token = strtok(NULL, ",");
    }
}

void print_csv_data(char data[MAX_LINES][MAX_COLUMNS][MAX_LINE_LENGTH], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%s ", data[i][j]);
        }
        printf("\n");
    }
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char data[MAX_LINES][MAX_COLUMNS][MAX_LINE_LENGTH];
    int rows = 0;
    int column_count;

    // Open the CSV file
    file = fopen("data.csv", "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Read each line from the CSV file
    while (fgets(line, sizeof(line), file) && rows < MAX_LINES) {
        parse_csv_line(line, data[rows], &column_count);
        rows++;
    }

    // Close the CSV file
    fclose(file);

    // Print the parsed data
    printf("Parsed CSV Data:\n");
    print_csv_data(data, rows, MAX_COLUMNS);

    return EXIT_SUCCESS;
}