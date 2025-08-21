//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELD_LENGTH 256
#define MAX_FIELDS 128

// Function to parse a CSV line
int parse_csv_line(const char *line, char fields[MAX_FIELDS][MAX_FIELD_LENGTH]) {
    int field_count = 0;
    char *token;
    char *line_copy = strdup(line); // Create a modifiable copy of the line

    token = strtok(line_copy, ",");
    while (token != NULL && field_count < MAX_FIELDS) {
        strncpy(fields[field_count], token, MAX_FIELD_LENGTH - 1);
        fields[field_count][MAX_FIELD_LENGTH - 1] = '\0'; // Ensure null termination
        field_count++;
        token = strtok(NULL, ",");
    }

    free(line_copy); // Free the duplicated line
    return field_count; // Return the number of fields parsed
}

// Function to read the CSV file and report its contents
void read_csv(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "In the dreary silence, I found no way to access the file: %s\n", filename);
        exit(EXIT_FAILURE);
    }
    
    char line[MAX_LINE_LENGTH];
    char fields[MAX_FIELDS][MAX_FIELD_LENGTH];
    
    printf("As I stand amidst the ruins, I grasp the remnants of information...\n");
    
    while (fgets(line, sizeof(line), file)) {
        if (line[0] == '\n') continue; // Ignore empty lines
        
        int field_count = parse_csv_line(line, fields);
        
        // Display the parsed fields
        for (int i = 0; i < field_count; i++) {
            printf("Field %d: %s\n", i + 1, fields[i]);
        }
        printf("----------------------------------------------\n");
    }

    fclose(file);
    printf("The echoes of knowledge have been retrieved from the abyss.\n");
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "In this desolate world, the command line lies barren of input. Provide a CSV file, you must.\n");
        exit(EXIT_FAILURE);
    }

    const char *filename = argv[1];
    read_csv(filename);

    return 0; // The journey back to reality begins...
}