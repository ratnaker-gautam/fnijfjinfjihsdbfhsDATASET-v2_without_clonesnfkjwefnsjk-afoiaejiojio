//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 100

// Function to trim newline character from string
void trim_newline(char *str) {
    char *pos;
    if ((pos = strchr(str, '\n')) != NULL) {
        *pos = '\0';
    }
}

// Function to read a CSV file and print its contents
void read_csv(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    int line_count = 0;

    while (fgets(line, sizeof(line), file)) {
        trim_newline(line);
        printf("Line %d: ", line_count + 1);

        // Splitting line into fields
        char *fields[MAX_FIELDS];
        int field_count = 0;

        char *token = strtok(line, ",");
        while (token != NULL && field_count < MAX_FIELDS) {
            fields[field_count++] = token; // Save the token
            token = strtok(NULL, ",");
        }

        // Printing fields
        for (int i = 0; i < field_count; i++) {
            printf("[%s] ", fields[i]);
        }
        printf("\n");

        line_count++;
    }

    fclose(file);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename.csv>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    printf("Surprise! Welcome to the CSV Reader!\n");
    printf("Reading data from: %s\n", argv[1]);

    read_csv(argv[1]);

    printf("Yay! Finished reading the CSV file. Happy coding!\n");
    return 0;
}