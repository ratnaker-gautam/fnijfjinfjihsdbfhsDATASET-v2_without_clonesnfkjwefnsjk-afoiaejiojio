//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: realistic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FILE_SIZE 100000

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    // Open the input file
    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        perror("Failed to open input file");
        return 2;
    }

    // Get the file size
    struct stat file_stats;
    fstat(fileno(input_file), &file_stats);
    long file_size = file_stats.st_size;

    // Calculate the number of lines in the file
    long num_lines = 0;
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, input_file) != NULL) {
        num_lines++;
    }

    // Print the file size and number of lines
    printf("File size: %ld bytes\n", file_size);
    printf("Number of lines: %ld\n", num_lines);

    // Skip the first 10 lines
    int skipped_lines = 0;
    for (int i = 0; i < 10; i++) {
        if (fgets(line, MAX_LINE_LENGTH, input_file) == NULL) {
            break;
        }
        skipped_lines++;
    }

    // Print the remaining lines
    for (int i = skipped_lines; i < num_lines; i++) {
        if (fgets(line, MAX_LINE_LENGTH, input_file) == NULL) {
            break;
        }
        printf("%s", line);
    }

    // Close the input file
    fclose(input_file);

    return 0;
}