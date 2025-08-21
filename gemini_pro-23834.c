//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Linus Torvalds style:
// - Use all lowercase variable names
// - Use short variable names
// - Use Hungarian notation
// - Use goto statements
// - Use lots of macros

#define max_line_len 1024
#define max_num_fields 10

int main(void) {
    char line[max_line_len];
    char *fields[max_num_fields];
    int num_fields;
    int i;

    // Open the CSV file
    FILE *fp = fopen("data.csv", "r");
    if (fp == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Read the first line of the file
    if (fgets(line, max_line_len, fp) == NULL) {
        perror("Error reading file");
        return EXIT_FAILURE;
    }

    // Parse the first line into fields
    num_fields = 0;
    char *p = strtok(line, ",");
    while (p != NULL) {
        fields[num_fields++] = p;
        p = strtok(NULL, ",");
    }

    // Print the field names
    printf("Field names:\n");
    for (i = 0; i < num_fields; i++) {
        printf("%s\n", fields[i]);
    }

    // Read the rest of the lines in the file
    while (fgets(line, max_line_len, fp) != NULL) {
        // Parse the line into fields
        num_fields = 0;
        p = strtok(line, ",");
        while (p != NULL) {
            fields[num_fields++] = p;
            p = strtok(NULL, ",");
        }

        // Print the field values
        printf("Field values:\n");
        for (i = 0; i < num_fields; i++) {
            printf("%s\n", fields[i]);
        }
    }

    // Close the file
    fclose(fp);

    return EXIT_SUCCESS;
}