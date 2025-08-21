//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILE_NAME 50
#define MAX_LINE_LENGTH 100

// Structure to store file information
typedef struct {
    char file_name[MAX_FILE_NAME];
    int line_count;
} file_info;

// Function to read a file and store its contents in a struct
file_info read_file(char *file_name) {
    file_info fi;
    FILE *file = fopen(file_name, "r");
    if (file == NULL) {
        printf("Error opening file %s\n", file_name);
        return fi;
    }

    // Count the number of lines in the file
    int line_count = 0;
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
        line_count++;
    }

    // Store the file name and line count in the struct
    strcpy(fi.file_name, file_name);
    fi.line_count = line_count;

    // Close the file
    fclose(file);

    return fi;
}

// Function to write a file with happy messages
void write_happy_file(char *file_name, file_info fi) {
    FILE *file = fopen(file_name, "w");
    if (file == NULL) {
        printf("Error opening file %s for writing\n", file_name);
        return;
    }

    // Write a happy message to the file
    fprintf(file, "Yay! Let's celebrate with some code!\n");

    // Write the file name and line count to the file
    fprintf(file, "File name: %s\nLine count: %d\n", fi.file_name, fi.line_count);

    // Close the file
    fclose(file);
}

int main() {
    // Read a file and store its contents in a struct
    file_info fi = read_file("happy_file.txt");
    if (fi.line_count == 0) {
        printf("No lines found in file %s\n", fi.file_name);
        return 1;
    }

    // Write a happy file with the contents of the struct
    write_happy_file("happy_file2.txt", fi);

    return 0;
}