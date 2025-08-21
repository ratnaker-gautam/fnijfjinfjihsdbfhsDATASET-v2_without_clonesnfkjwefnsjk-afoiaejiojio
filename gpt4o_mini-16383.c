//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_COLUMNS 100

// Function to calculate the number of columns in a CSV line
int count_columns(const char *line) {
    int count = 0;
    char *token;
    char *line_copy = strdup(line); // Duplicate the line to avoid modifying the original

    token = strtok(line_copy, ",");
    while (token != NULL) {
        count++;
        token = strtok(NULL, ",");
    }
    free(line_copy);
    return count;
}

// Function to read and display a CSV file
void read_csv(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Unable to open file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    int row_number = 0;

    // Read the header line
    if (fgets(line, sizeof(line), file)) {
        int num_columns = count_columns(line);
        printf("Header: %s\n", line);
        printf("Number of Columns: %d\n", num_columns);
        
        // Process the rest of the file
        while (fgets(line, sizeof(line), file)) {
            row_number++;
            printf("Row %d: %s", row_number, line);
            int columns_in_row = count_columns(line);
            printf("Columns in this row: %d\n", columns_in_row);
          
            // Tokenize the line for further processing
            char *token;
            char *line_copy = strdup(line); // Duplicate the line to tokenize it
            int column_number = 0;

            token = strtok(line_copy, ",");
            while (token != NULL) {
                printf("Column %d: %s\n", column_number + 1, token);
                token = strtok(NULL, ",");
                column_number++;
            }
            free(line_copy);
        }
    }

    fclose(file);
}

// Function to demonstrate mathematical operations based on CSV data
void perform_calculations(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Unable to open file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    int sum = 0;
    int row_count = 0;

    // Skip the header line
    fgets(line, sizeof(line), file);
    
    // Initialize columns for integer values (assuming integer values only for simplicity)
    int values[MAX_NUM_COLUMNS] = {0};

    // Read and process each line
    while (fgets(line, sizeof(line), file)) {
        row_count++;
        
        // Tokenize the line and convert values to integers
        char *token;
        int column = 0;

        token = strtok(line, ",");
        while (token != NULL) {
            if (column < MAX_NUM_COLUMNS) {
                values[column] = atoi(token); // Convert to integer
                sum += values[column]; // Sum up the values
                column++;
            }
            token = strtok(NULL, ",");
        }
    }

    fclose(file);
    printf("Total Sum of the CSV numeric values: %d\n", sum);
    printf("Total Rows Processed: %d\n", row_count);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename.csv>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];

    read_csv(filename);
    perform_calculations(filename);

    return EXIT_SUCCESS;
}