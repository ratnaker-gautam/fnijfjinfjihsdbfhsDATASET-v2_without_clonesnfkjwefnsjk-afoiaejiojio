//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE (1024 * 1024) // 1 MB

typedef struct {
    char magic[4]; // file signature
    int version; // version number
    char name[32]; // file name
    int size; // file size in bytes
} FileHeader;

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <input_file> <output_dir>\n", argv[0]);
        return 1;
    }

    char *input_file = argv[1];
    char *output_dir = argv[2];

    FILE *input = fopen(input_file, "rb");
    if (input == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    char buffer[MAX_FILE_SIZE];
    fread(buffer, 1, MAX_FILE_SIZE, input);
    fclose(input);

    FileHeader header;
    memcpy(&header, buffer, sizeof(FileHeader));

    if (strcmp(header.magic, "MEDV")!= 0 || header.version!= 1) {
        printf("Error: Invalid file format.\n");
        return 1;
    }

    char *file_name = strdup(header.name);
    char *file_path = malloc(strlen(output_dir) + strlen(file_name) + 2);
    sprintf(file_path, "%s/%s", output_dir, file_name);

    FILE *output = fopen(file_path, "wb");
    if (output == NULL) {
        printf("Error: Could not create output file.\n");
        free(file_path);
        free(file_name);
        return 1;
    }

    fwrite(buffer + sizeof(FileHeader), 1, header.size, output);
    fclose(output);

    printf("File successfully recovered: %s\n", file_path);

    free(file_path);
    free(file_name);

    return 0;
}