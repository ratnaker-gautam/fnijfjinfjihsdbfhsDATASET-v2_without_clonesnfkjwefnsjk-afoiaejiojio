//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 64

// Function to trim whitespace from the start and end of a string
char* trim_whitespace(char* str) {
    char* end;

    // Trim leading space
    while (*str == ' ') str++;

    // Trim trailing space
    end = str + strlen(str) - 1;
    while (end > str && *end == ' ') end--;

    // Null terminate after last non-space character
    *(end + 1) = '\0';

    return str;
}

// Function to split a line by a delimiter and store in fields array
int split_line(char* line, char* fields[], const char* delimiter) {
    int count = 0;
    char* token = strtok(line, delimiter);
    
    while (token != NULL && count < MAX_FIELDS) {
        fields[count++] = trim_whitespace(token);
        token = strtok(NULL, delimiter);
    }
    
    return count;
}

// CSV Reader function
void read_csv(const char* filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    char* fields[MAX_FIELDS];

    // Read each line from the CSV file
    while (fgets(line, sizeof(line), file)) {
        int num_fields = split_line(line, fields, ",");
        
        // Print the parsed fields
        for (int i = 0; i < num_fields; i++) {
            if (i > 0) printf(", ");
            printf("[%s]", fields[i]);
        }
        printf("\n");
    }

    fclose(file);
}

// Main function: Entry point of the program
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <csv_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    read_csv(argv[1]);

    return EXIT_SUCCESS;
}