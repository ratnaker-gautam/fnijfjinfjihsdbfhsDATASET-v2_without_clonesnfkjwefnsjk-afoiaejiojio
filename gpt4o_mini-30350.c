//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_COLUMNS 100

// Function to read a CSV file and print its contents
void read_csv(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    int line_number = 0;
    
    // Print column headers
    if (fgets(line, sizeof(line), file) != NULL) {
        printf("Column Headers: %s", line);
    } else {
        fprintf(stderr, "Could not read headers from file\n");
        fclose(file);
        return;
    }

    // Process each line of the CSV
    while (fgets(line, sizeof(line), file)) {
        line_number++;
        char *token;
        int column_count = 0;

        // Extract and print each column
        token = strtok(line, ",");
        while (token != NULL) {
            printf("Line %d, Column %d: %s\n", line_number, column_count + 1, token);
            token = strtok(NULL, ",");
            column_count++;
        }
    }

    printf("Total Lines Read: %d\n", line_number);
    fclose(file);
}

// Function to count total occurrences of a specific value in a column
int count_column_value(const char *filename, int column_index, const char *value) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return -1;
    }

    char line[MAX_LINE_LENGTH];
    int line_number = 0;
    int count = 0;

    // Skip headers
    if (fgets(line, sizeof(line), file) == NULL) {
        fprintf(stderr, "Could not read headers from file\n");
        fclose(file);
        return -1;
    }

    // Process CSV lines
    while (fgets(line, sizeof(line), file)) {
        line_number++;
        char *token;
        int column_count = 0;

        // Extract each column
        token = strtok(line, ",");
        while (token != NULL) {
            if (column_count == column_index && strcmp(token, value) == 0) {
                count++;
            }
            token = strtok(NULL, ",");
            column_count++;
        }
    }

    fclose(file);
    return count;
}

// Function to calculate the average of numeric values in a specified column
double calculate_column_average(const char *filename, int column_index) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return -1;
    }

    char line[MAX_LINE_LENGTH];
    int line_number = 0;
    double sum = 0.0;
    int count = 0;

    // Skip headers
    if (fgets(line, sizeof(line), file) == NULL) {
        fprintf(stderr, "Could not read headers from file\n");
        fclose(file);
        return -1;
    }

    // Process CSV lines
    while (fgets(line, sizeof(line), file)) {
        line_number++;
        char *token;
        int column_count = 0;

        // Extract each column
        token = strtok(line, ",");
        while (token != NULL) {
            if (column_count == column_index) {
                sum += atof(token);
                count++;
            }
            token = strtok(NULL, ",");
            column_count++;
        }
    }

    fclose(file);
    return (count > 0) ? (sum / count) : 0.0;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];

    printf("Reading CSV file: %s\n", filename);
    read_csv(filename);

    int column_index = 1; // Adjust the column index based on the CSV structure
    const char *value_to_count = "100"; // Example value to count in the specified column

    int occurrences = count_column_value(filename, column_index, value_to_count);
    if (occurrences >= 0) {
        printf("Occurrences of value '%s' in column %d: %d\n", value_to_count, column_index + 1, occurrences);
    }

    double average = calculate_column_average(filename, 2); // Use an appropriate column index
    printf("Average of values in column 3: %.2f\n", average);

    return EXIT_SUCCESS;
}