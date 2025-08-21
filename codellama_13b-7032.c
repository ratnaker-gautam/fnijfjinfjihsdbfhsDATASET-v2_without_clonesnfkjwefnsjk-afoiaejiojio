//Code Llama-13B DATASET v1.0 Category: Building a CSV Reader ; Style: imaginative
/*
 * CSV Reader Example
 *
 * This program reads a CSV file and prints the data in a formatted way.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CSV_FILE "example.csv"

// Function to read a CSV file
void read_csv(const char *file) {
    // Open the file
    FILE *fp = fopen(file, "r");
    if (fp == NULL) {
        printf("Error: Could not open file %s\n", file);
        return;
    }

    // Read the first line of the file
    char *line = NULL;
    size_t len = 0;
    ssize_t read = getline(&line, &len, fp);
    if (read == -1) {
        printf("Error: Could not read from file %s\n", file);
        fclose(fp);
        return;
    }

    // Split the first line into individual fields
    char **fields = NULL;
    int num_fields = 0;
    split_csv_line(line, &fields, &num_fields);

    // Print the header row
    for (int i = 0; i < num_fields; i++) {
        printf("%s, ", fields[i]);
    }
    printf("\n");

    // Read and print the rest of the file
    while ((read = getline(&line, &len, fp)) != -1) {
        split_csv_line(line, &fields, &num_fields);
        for (int i = 0; i < num_fields; i++) {
            printf("%s, ", fields[i]);
        }
        printf("\n");
    }

    // Clean up
    free(line);
    free(fields);
    fclose(fp);
}

// Function to split a CSV line into individual fields
void split_csv_line(char *line, char ***fields, int *num_fields) {
    *num_fields = 0;

    // Split the line into individual fields
    char *token = strtok(line, ",");
    while (token != NULL) {
        (*fields)[*num_fields] = token;
        *num_fields += 1;
        token = strtok(NULL, ",");
    }
}

int main(void) {
    // Read the CSV file
    read_csv(CSV_FILE);

    return 0;
}