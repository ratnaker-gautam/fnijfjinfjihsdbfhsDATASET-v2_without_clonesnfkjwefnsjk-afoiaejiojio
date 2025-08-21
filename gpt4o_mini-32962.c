//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 1000
#define MAX_LINE_LENGTH 256

// Function to trim leading and trailing whitespaces
char* trim_whitespace(char* str) {
    char* end;

    // Trim leading space
    while(isspace((unsigned char)*str)) str++;

    if(*str == 0)  // All spaces?
        return str;

    // Trim trailing space
    end = str + strlen(str) - 1;
    while(end > str && isspace((unsigned char)*end)) end--;

    // Null terminate after the last non-space character
    *(end + 1) = '\0';

    return str;
}

// Function to process each line: display it and count words
void process_line(char* line) {
    // Trim whitespace from the line
    line = trim_whitespace(line);
    
    if (strlen(line) == 0) {
        printf("Empty line detected.\n");
        return;
    }

    // Count words in the line
    int word_count = 0;
    char* token = strtok(line, " ");
    while (token != NULL) {
        word_count++;
        token = strtok(NULL, " ");
    }

    // Display processed line and word count
    printf("Processed Line: \"%s\"\n", line);
    printf("Word Count: %d\n", word_count);
}

// Function to read lines from a file and process each
void read_and_process_file(const char* filename) {
    FILE* file = fopen(filename, "r");
    char lines[MAX_LINES][MAX_LINE_LENGTH];
    int line_count = 0;

    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    // Read lines from file
    while (fgets(lines[line_count], MAX_LINE_LENGTH, file) && line_count < MAX_LINES) {
        // Process the line
        process_line(lines[line_count]);
        line_count++;
    }

    fclose(file);
}

// Main function to execute the program
int main(int argc, char* argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    printf("Processing file: %s\n", argv[1]);
    
    // Read and process the specified file
    read_and_process_file(argv[1]);

    printf("\nProcessing complete.\n");
    return EXIT_SUCCESS;
}