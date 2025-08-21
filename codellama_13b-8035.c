//Code Llama-13B DATASET v1.0 Category: Building a CSV Reader ; Style: happy
// Building a CSV Reader example program in a happy style

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELD_LENGTH 1024

// Function to read a CSV file and print its contents
void read_csv(const char *filename) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char field[MAX_FIELD_LENGTH];
    char *token;
    int line_num = 1;

    // Open the file
    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: Unable to open file %s\n", filename);
        return;
    }

    // Read each line of the file
    while (fgets(line, MAX_LINE_LENGTH, fp) != NULL) {
        // Print the line number
        printf("Line %d: ", line_num);

        // Tokenize the line
        token = strtok(line, ",");
        while (token != NULL) {
            // Print the field
            printf("%s ", token);

            // Get the next token
            token = strtok(NULL, ",");
        }

        // Print a newline
        printf("\n");

        // Increment the line number
        line_num++;
    }

    // Close the file
    fclose(fp);
}

int main(int argc, char *argv[]) {
    // Check the number of arguments
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Read the CSV file
    read_csv(argv[1]);

    return 0;
}