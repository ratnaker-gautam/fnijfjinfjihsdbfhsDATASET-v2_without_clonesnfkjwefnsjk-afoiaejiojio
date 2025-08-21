//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE (1000 * 1024 * 1024)

typedef struct {
    char magic[4];
    int version;
    int file_size;
    char data[MAX_FILE_SIZE];
} file_header;

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s input_file output_file\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "rb");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    file_header header;
    fread(&header, sizeof(header), 1, input_file);

    if (strncmp(header.magic, "HDR", 3)!= 0) {
        printf("Input file is not a valid HDR file.\n");
        fclose(input_file);
        return 1;
    }

    FILE *output_file = fopen(argv[2], "wb");
    if (output_file == NULL) {
        printf("Error opening output file.\n");
        fclose(input_file);
        return 1;
    }

    fwrite(&header, sizeof(header), 1, output_file);

    char buffer[1024];
    int bytes_read;
    while ((bytes_read = fread(buffer, 1, sizeof(buffer), input_file)) > 0) {
        fwrite(buffer, 1, bytes_read, output_file);
    }

    fclose(input_file);
    fclose(output_file);

    printf("File recovery complete!\n");
    return 0;
}