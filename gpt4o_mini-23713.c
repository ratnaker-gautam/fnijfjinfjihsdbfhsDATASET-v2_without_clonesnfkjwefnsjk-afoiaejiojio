//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_COLUMNS 100

// Function to split a CSV line into tokens
int split_csv_line(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    char *token = strtok(line, ",");
    
    while (token != NULL && count < max_tokens) {
        tokens[count++] = token;
        token = strtok(NULL, ",");
    }
    
    return count;
}

// Function to print the header
void print_header(char *headers[], int column_count) {
    for (int i = 0; i < column_count; i++) {
        printf("%-15s", headers[i]);
    }
    printf("\n");
    for (int i = 0; i < column_count; i++) {
        printf("----------------");
    }
    printf("\n");
}

// Main function to read a CSV file
int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <csv_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    char line[MAX_LINE_LENGTH];
    char *headers[MAX_COLUMNS];
    char *tokens[MAX_COLUMNS];
    int column_count = 0;

    // Read the header line
    if (fgets(line, sizeof(line), file) != NULL) {
        column_count = split_csv_line(line, headers, MAX_COLUMNS);
        print_header(headers, column_count);
    }

    // Read the data lines
    while (fgets(line, sizeof(line), file) != NULL) {
        int token_count = split_csv_line(line, tokens, MAX_COLUMNS);
        for (int i = 0; i < token_count; i++) {
            printf("%-15s", tokens[i]);
        }
        printf("\n");
    }

    fclose(file);
    return EXIT_SUCCESS;
}