//Falcon-180B DATASET v1.0 Category: File handling ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_LINES 1000

// Struct to store each line of text
typedef struct {
    char text[MAX_LINE_LENGTH];
    size_t length;
} Line;

// Function to read file and store each line in an array of structs
int read_file(const char* filename, Line* lines, size_t* num_lines) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", filename);
        return 1;
    }

    char buffer[MAX_LINE_LENGTH];
    size_t num_lines_read = 0;

    while (fgets(buffer, MAX_LINE_LENGTH, file)!= NULL) {
        if (num_lines_read >= MAX_NUM_LINES) {
            printf("Error: file contains too many lines\n");
            fclose(file);
            return 1;
        }

        lines[num_lines_read].length = strlen(buffer);
        strcpy(lines[num_lines_read].text, buffer);
        num_lines_read++;
    }

    fclose(file);
    *num_lines = num_lines_read;
    return 0;
}

// Function to write array of structs to file
int write_file(const char* filename, const Line* lines, size_t num_lines) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error opening file: %s\n", filename);
        return 1;
    }

    for (size_t i = 0; i < num_lines; i++) {
        fwrite(lines[i].text, lines[i].length, 1, file);
        fwrite("\n", 1, 1, file);
    }

    fclose(file);
    return 0;
}

int main() {
    // Initialize array of structs to store file contents
    Line lines[MAX_NUM_LINES];
    size_t num_lines = 0;

    // Read file into array of structs
    int result = read_file("example.txt", lines, &num_lines);
    if (result!= 0) {
        return result;
    }

    // Print file contents to console
    for (size_t i = 0; i < num_lines; i++) {
        printf("%s", lines[i].text);
    }

    // Write file contents to new file
    result = write_file("new_file.txt", lines, num_lines);
    if (result!= 0) {
        return result;
    }

    printf("File successfully written to new_file.txt\n");
    return 0;
}