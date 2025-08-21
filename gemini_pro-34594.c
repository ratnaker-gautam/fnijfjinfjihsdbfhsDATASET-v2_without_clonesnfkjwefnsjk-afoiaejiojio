//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of columns in a CSV file
#define MAX_COLUMNS 100

// Define the maximum number of characters in a CSV field
#define MAX_FIELD_LENGTH 1000

// Main function
int main() {
    // Open the CSV file
    FILE *fp = fopen("data.csv", "r");
    if (fp == NULL) {
        perror("Error opening file");
        return -1;
    }

    // Read the header line
    char line[MAX_FIELD_LENGTH];
    if (fgets(line, MAX_FIELD_LENGTH, fp) == NULL) {
        perror("Error reading header line");
        fclose(fp);
        return -1;
    }

    // Parse the header line to get the column names
    char *columns[MAX_COLUMNS];
    int num_columns = 0;
    char *token = strtok(line, ",");
    while (token != NULL) {
        columns[num_columns] = token;
        num_columns++;
        token = strtok(NULL, ",");
    }

    // Read the data lines
    int line_num = 0;
    while (fgets(line, MAX_FIELD_LENGTH, fp) != NULL) {
        line_num++;

        // Parse the data line to get the field values
        char *fields[MAX_COLUMNS];
        int num_fields = 0;
        token = strtok(line, ",");
        while (token != NULL) {
            fields[num_fields] = token;
            num_fields++;
            token = strtok(NULL, ",");
        }

        // Check if the number of fields matches the number of columns
        if (num_fields != num_columns) {
            printf("Error: line %d has %d fields, expected %d\n", line_num, num_fields, num_columns);
            continue;
        }

        // Print the field values
        for (int i = 0; i < num_fields; i++) {
            printf("%s: %s\n", columns[i], fields[i]);
        }

        printf("\n");
    }

    // Close the CSV file
    fclose(fp);

    return 0;
}