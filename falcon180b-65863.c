//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 512

int main() {
    FILE *input_file, *output_file;
    char buffer[BUFFER_SIZE];
    char *filename = "data.txt";
    int file_size;

    // Open input file
    input_file = fopen(filename, "rb");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    // Get file size
    fseek(input_file, 0, SEEK_END);
    file_size = ftell(input_file);
    rewind(input_file);

    // Allocate memory for file contents
    char *file_contents = malloc(file_size);
    if (file_contents == NULL) {
        printf("Error allocating memory.\n");
        fclose(input_file);
        return 1;
    }

    // Read file contents into memory
    fread(file_contents, file_size, 1, input_file);
    fclose(input_file);

    // Open output file
    output_file = fopen("recovery.txt", "wb");
    if (output_file == NULL) {
        printf("Error opening output file.\n");
        free(file_contents);
        return 1;
    }

    // Write file contents to output file
    fwrite(file_contents, file_size, 1, output_file);
    fclose(output_file);

    printf("File recovery successful.\n");
    free(file_contents);

    return 0;
}