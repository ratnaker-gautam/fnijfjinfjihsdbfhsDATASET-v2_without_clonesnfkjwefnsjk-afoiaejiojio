//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE (1024 * 1024 * 10) // 10 MB

typedef struct {
    char filename[256];
    unsigned int filesize;
    unsigned int data_offset;
    unsigned int data_size;
} FileHeader;

int main() {
    FILE *input_file, *output_file;
    unsigned char *buffer;
    unsigned int buffer_size = MAX_FILE_SIZE;
    FileHeader header;
    unsigned int i, j;

    // Open input file
    input_file = fopen("input.dat", "rb");
    if (input_file == NULL) {
        printf("Error: Could not open input file!\n");
        return 1;
    }

    // Read file header
    fread(&header, sizeof(header), 1, input_file);

    // Allocate buffer for file data
    buffer = (unsigned char*) malloc(header.data_size);
    if (buffer == NULL) {
        printf("Error: Could not allocate memory for data buffer!\n");
        fclose(input_file);
        return 1;
    }

    // Read file data
    fseek(input_file, header.data_offset, SEEK_SET);
    fread(buffer, 1, header.data_size, input_file);
    fclose(input_file);

    // Open output file
    output_file = fopen("output.dat", "wb");
    if (output_file == NULL) {
        printf("Error: Could not open output file!\n");
        free(buffer);
        return 1;
    }

    // Write file header
    fwrite(&header, sizeof(header), 1, output_file);

    // Write file data
    fwrite(buffer, 1, header.data_size, output_file);
    fclose(output_file);

    free(buffer);
    printf("File recovery successful!\n");
    return 0;
}