//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    // Check if the user has provided a database file name
    if (argc < 2) {
        fprintf(stderr, "Error: No database file name provided\n");
        return EXIT_FAILURE;
    }

    // Open the database file
    FILE *db = fopen(argv[1], "r");
    if (db == NULL) {
        perror("Error opening database file");
        return EXIT_FAILURE;
    }

    // Read the database file into a buffer
    char buffer[BUFFER_SIZE];
    size_t nread;
    while ((nread = fread(buffer, 1, BUFFER_SIZE, db)) > 0) {
        // Process the buffer
        char *line = strtok(buffer, "\n");
        while (line != NULL) {
            // Parse the line
            char *fields[10];
            int num_fields = 0;
            char *field = strtok(line, ",");
            while (field != NULL) {
                fields[num_fields++] = field;
                field = strtok(NULL, ",");
            }

            // Print the fields
            for (int i = 0; i < num_fields; i++) {
                printf("%s ", fields[i]);
            }
            printf("\n");

            // Get the next line
            line = strtok(NULL, "\n");
        }
    }

    // Close the database file
    fclose(db);

    return EXIT_SUCCESS;
}