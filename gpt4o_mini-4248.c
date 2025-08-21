//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 100

// Function to split a line into fields
int split_line(char* line, char* fields[], const char* delimiter) {
    int count = 0;
    char* token = strtok(line, delimiter);
    while (token != NULL) {
        fields[count++] = token;
        token = strtok(NULL, delimiter);
    }
    return count;
}

// Function to read a CSV file
void read_csv(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    char* fields[MAX_FIELDS];
    int line_count = 0;

    // Read each line from the file
    while (fgets(line, sizeof(line), file)) {
        line_count++;
        // Clean the line to remove the newline character
        line[strcspn(line, "\n")] = 0;

        // Split the line into fields using a comma as a delimiter
        int field_count = split_line(line, fields, ",");
        
        // Display the fields read
        printf("Line %d: ", line_count);
        for (int i = 0; i < field_count; i++) {
            printf("[%s]", fields[i]);
            if (i < field_count - 1) {
                printf(", ");
            }
        }
        printf("\n");
    }

    fclose(file);
}

// Main function
int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <csv_file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    
    // Read the CSV file provided as command line argument
    read_csv(argv[1]);

    return EXIT_SUCCESS;
}