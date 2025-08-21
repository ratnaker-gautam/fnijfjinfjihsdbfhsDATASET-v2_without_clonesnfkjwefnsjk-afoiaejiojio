//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    // Open the CSV file
    FILE *fp = fopen("data.csv", "r");
    if (fp == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Read the header line
    char line[1024];
    if (fgets(line, sizeof(line), fp) == NULL) {
        perror("Error reading header line");
        fclose(fp);
        return EXIT_FAILURE;
    }

    // Parse the header line into an array of column names
    char *columns[10];
    int num_columns = 0;
    char *token = strtok(line, ",");
    while (token != NULL) {
        columns[num_columns++] = token;
        token = strtok(NULL, ",");
    }

    // Read the data lines
    while (fgets(line, sizeof(line), fp) != NULL) {
        // Parse the data line into an array of values
        char *values[10];
        int num_values = 0;
        token = strtok(line, ",");
        while (token != NULL) {
            values[num_values++] = token;
            token = strtok(NULL, ",");
        }

        // Print the values
        for (int i = 0; i < num_values; i++) {
            printf("%s: %s\n", columns[i], values[i]);
        }
        printf("\n");
    }

    // Close the file
    fclose(fp);

    return EXIT_SUCCESS;
}