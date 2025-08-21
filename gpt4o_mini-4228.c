//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_COLUMNS 100

// Function to trim newline characters from the end of a string
void trim_newline(char *str) {
    size_t length = strlen(str);
    if (length > 0 && str[length - 1] == '\n') {
        str[length - 1] = '\0';
    }
}

// Function to read a CSV file and print its contents
void read_csv(const char *file_name) {
    FILE *file = fopen(file_name, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    char *columns[MAX_COLUMNS];
    
    // Read the file line by line
    while (fgets(line, sizeof(line), file)) {
        trim_newline(line); // Remove newline character from the end

        // Split the line into columns
        char *token = strtok(line, ",");
        int column_index = 0;

        while (token != NULL && column_index < MAX_COLUMNS) {
            columns[column_index] = strdup(token); // Allocate memory for the string
            if (columns[column_index] == NULL) {
                perror("Error allocating memory");
                fclose(file);
                return;
            }
            column_index++;
            token = strtok(NULL, ",");
        }

        // Print the columns
        printf("Row:\n");
        for (int i = 0; i < column_index; i++) {
            printf("Column %d: %s\n", i + 1, columns[i]);
            free(columns[i]); // Free allocated memory for each column
        }
        printf("\n");
    }

    fclose(file);
}

// Main function to handle command-line arguments
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <csv_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    read_csv(argv[1]);
    return EXIT_SUCCESS;
}