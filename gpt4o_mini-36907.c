//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_COLUMNS 100

void parse_csv_line(char *line, char *columns[], int *column_count) {
    char *token;
    int count = 0;

    // To handle quotes, we will use a state variable
    int in_quotes = 0;

    // Start processing the line
    token = strtok(line, ",");
    while (token != NULL) {
        // If the token starts with a quote, check for quote termination
        if (token[0] == '\"') {
            in_quotes = 1;
            // Remove the starting quote for the first field
            token++;
        }

        // Check if it ends with a quote
        char *end_quote = strchr(token, '\"');
        if (end_quote != NULL) {
            // If the token ends with a quote and it was a single token,
            // set in_quotes back to 0
            if (in_quotes && end_quote[strlen(end_quote) - 1] == '\0') {
                in_quotes = 0;
            }
        }

        // Check if we're at the end of the line and still in quotes
        if (in_quotes) {
            strcat(token, ",");
            token = strtok(NULL, ",");
            continue;
        }

        // Store the token in the columns array
        if (count < MAX_COLUMNS) {
            columns[count++] = strdup(token);
        }
        token = strtok(NULL, ",");
    }

    *column_count = count;
}

void free_columns(char *columns[], int column_count) {
    for (int i = 0; i < column_count; i++) {
        free(columns[i]);
    }
}

void read_csv_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    int line_number = 0;

    while (fgets(line, sizeof(line), file)) {
        line_number++;
        char *columns[MAX_COLUMNS];
        int column_count = 0;

        // Remove newline character from the line
        line[strcspn(line, "\n")] = 0;

        parse_csv_line(line, columns, &column_count);

        // Print the parsed data
        printf("Line %d:\n", line_number);
        for (int i = 0; i < column_count; i++) {
            printf("Column %d: %s\n", i + 1, columns[i]);
        }

        free_columns(columns, column_count);
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    read_csv_file(argv[1]);

    return 0;
}