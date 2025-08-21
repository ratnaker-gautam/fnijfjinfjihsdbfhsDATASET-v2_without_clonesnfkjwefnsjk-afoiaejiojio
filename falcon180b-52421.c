//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1024

// Function to split a string by a delimiter
char* split(char* str, char delimiter) {
    char *token = strtok(str, delimiter);
    return token;
}

// Function to read a CSV file and print its contents
void read_csv_file(FILE* file) {
    char line[MAX_LINE_SIZE];
    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        // Remove trailing newline character
        line[strcspn(line, "\n")] = '\0';

        // Split the line by commas
        char* token = split(line, ',');

        // Print each token
        while (token!= NULL) {
            printf("%s ", token);
            token = split(NULL, ',');
        }
        printf("\n");
    }
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <csv_file>\n", argv[0]);
        return 1;
    }

    // Open the CSV file
    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    // Read the CSV file and print its contents
    read_csv_file(file);

    // Close the CSV file
    fclose(file);

    return 0;
}