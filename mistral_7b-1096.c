//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function prototypes
void transform_line(char *line);
void read_file(FILE *input_file, FILE *output_file);

int main(int argc, char *argv[]) {
    FILE *input_file = NULL;
    FILE *output_file = NULL;

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        perror("Error opening input file");
        return 1;
    }

    output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        perror("Error opening output file");
        fclose(input_file);
        return 1;
    }

    read_file(input_file, output_file);
    fclose(input_file);
    fclose(output_file);

    printf("Text processing completed successfully!\n");
    return 0;
}

void read_file(FILE *input_file, FILE *output_file) {
    char line[1024] = {0};
    size_t bytes_read = 0;

    while (fgets(line, sizeof(line), input_file) != NULL) {
        transform_line(line);
        fprintf(output_file, "%s", line);
        bytes_read += strlen(line) + 1; // +1 for newline character
    }

    if (feof(input_file)) {
        if (ferror(input_file)) {
            perror("Error reading file");
            return;
        }
    }

    // Free memory if necessary
    // ...

    printf("Processed %ld bytes of data.\n", bytes_read);
}

void transform_line(char *line) {
    int i = 0;

    while (line[i] != '\0') {
        if (isalpha(line[i])) {
            line[i] = toupper(line[i]);
        }
        i++;
    }
}