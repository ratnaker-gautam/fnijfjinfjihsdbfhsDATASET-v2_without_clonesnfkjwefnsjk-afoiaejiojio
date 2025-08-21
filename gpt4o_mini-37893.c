//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 128

void read_csv(const char *filename) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char *fields[MAX_FIELDS];
    int line_count = 0;

    // Open the CSV file
    file = fopen(filename, "r");
    if (file == NULL) {
        perror("Oh, cruel fate! The file cannot be opened!");
        exit(EXIT_FAILURE);
    }

    // Read the file line by line
    while (fgets(line, sizeof(line), file)) {
        line_count++;
        int field_count = 0;

        // Tokenize the line with commas
        char *token = strtok(line, ",");
        while (token != NULL && field_count < MAX_FIELDS) {
            fields[field_count++] = token;
            token = strtok(NULL, ",");
        }

        // Display the extracted fields in Shakespearean style
        printf("In this verse of mine, the line %d hath spoken thus:\n", line_count);
        for (int i = 0; i < field_count; i++) {
            printf("Field %d: %s\n", i + 1, fields[i]);
        }
        printf("\n");
    }

    // Close the file
    fclose(file);
    printf("Ah, the reading of this file is now complete, farewell!\n");
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Oh, woe is me! Thou must provide the name of the CSV to read.\n");
        return EXIT_FAILURE;
    }

    read_csv(argv[1]);

    return EXIT_SUCCESS;
}