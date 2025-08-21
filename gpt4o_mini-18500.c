//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 100

// Function to remove trailing newline character from a string
void strip_newline(char *str) {
    size_t length = strlen(str);
    if (length > 0 && str[length - 1] == '\n') {
        str[length - 1] = '\0';
    }
}

// Function to read a CSV file and print its contents
void read_csv(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Failed to open file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        strip_newline(line);
        
        char *fields[MAX_FIELDS];
        int field_count = 0;

        // Tokenize the line using comma as a delimiter
        char *token = strtok(line, ",");
        while (token != NULL) {
            fields[field_count++] = token;
            token = strtok(NULL, ",");
        }

        // Print fields
        printf("Line: ");
        for (int i = 0; i < field_count; i++) {
            printf("%s", fields[i]);
            if (i < field_count - 1) {
                printf(" | ");
            }
        }
        printf("\n");
    }

    fclose(file);
}

// Main function for command-line execution
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    read_csv(argv[1]);

    return 0;
}