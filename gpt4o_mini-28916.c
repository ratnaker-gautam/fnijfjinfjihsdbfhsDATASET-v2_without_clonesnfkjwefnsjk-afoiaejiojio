//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_COLUMNS 100

void trim_newline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

void parse_csv_line(char *line, char **columns, int *num_columns) {
    char *token;
    *num_columns = 0;
    token = strtok(line, ",");
    while (token != NULL && *num_columns < MAX_COLUMNS) {
        columns[(*num_columns)++] = strdup(token); // Dynamically allocate memory for each token
        token = strtok(NULL, ",");
    }
}

void print_csv_content(const char *filename) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char *columns[MAX_COLUMNS];
    int num_columns;
    
    file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open file");
        return;
    }

    while (fgets(line, sizeof(line), file)) {
        trim_newline(line);
        parse_csv_line(line, columns, &num_columns);
        
        for (int i = 0; i < num_columns; i++) {
            printf("[%s]", columns[i]);
            free(columns[i]); // Free each dynamically allocated token
        }
        printf("\n");
    }
    
    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <csv_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    print_csv_content(argv[1]);

    return EXIT_SUCCESS;
}