//Falcon-180B DATASET v1.0 Category: File handling ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256

typedef struct {
    char filename[MAX_LINE_LENGTH];
    FILE *fp;
} file_t;

int main(int argc, char *argv[]) {
    // Check if the correct number of arguments were provided
    if (argc!= 3) {
        printf("Usage: %s <filename> <operation>\n", argv[0]);
        return 1;
    }

    // Open the file for reading
    file_t file;
    strcpy(file.filename, argv[1]);
    file.fp = fopen(file.filename, "r");

    // Check if the file was opened successfully
    if (file.fp == NULL) {
        printf("Error opening file: %s\n", file.filename);
        return 1;
    }

    // Perform the specified operation
    if (strcmp(argv[2], "count") == 0) {
        count_lines(&file);
    } else if (strcmp(argv[2], "reverse") == 0) {
        reverse_lines(&file);
    } else {
        printf("Invalid operation: %s\n", argv[2]);
    }

    // Close the file
    fclose(file.fp);

    return 0;
}

void count_lines(file_t *file) {
    char line[MAX_LINE_LENGTH];
    int count = 0;

    // Read each line in the file
    while (fgets(line, MAX_LINE_LENGTH, file->fp)!= NULL) {
        count++;
    }

    // Print the total number of lines
    printf("Total lines: %d\n", count);
}

void reverse_lines(file_t *file) {
    char line[MAX_LINE_LENGTH];
    char reversed_line[MAX_LINE_LENGTH];

    // Read each line in the file
    while (fgets(line, MAX_LINE_LENGTH, file->fp)!= NULL) {
        // Reverse the line
        int i = strlen(line) - 1;
        int j = 0;
        while (i >= j) {
            reversed_line[j] = line[i];
            i--;
            j++;
        }
        reversed_line[j] = '\0';

        // Print the reversed line
        printf("%s", reversed_line);
    }
}