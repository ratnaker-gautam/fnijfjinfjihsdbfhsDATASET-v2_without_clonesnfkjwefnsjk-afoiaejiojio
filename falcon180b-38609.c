//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_SIZE (1024 * 1024 * 10) // 10 MB

typedef struct {
    char magic[4];
    int version;
    int num_files;
    int file_sizes[1024]; // maximum of 1024 files
} Header;

typedef struct {
    char filename[256];
    int filesize;
    int offset;
} FileEntry;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "rb");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    Header header;
    if (fread(&header, sizeof(header), 1, input_file)!= 1) {
        printf("Error reading header.\n");
        fclose(input_file);
        return 1;
    }

    if (strncmp(header.magic, "DATA", 4)!= 0 || header.version!= 1) {
        printf("Invalid header.\n");
        fclose(input_file);
        return 1;
    }

    int num_files = header.num_files;
    FileEntry entries[1024];

    for (int i = 0; i < num_files; i++) {
        if (fread(&entries[i], sizeof(entries[i]), 1, input_file)!= 1) {
            printf("Error reading file entry.\n");
            fclose(input_file);
            return 1;
        }
    }

    fclose(input_file);

    printf("Recovering files...\n");

    for (int i = 0; i < num_files; i++) {
        FILE *output_file = fopen(entries[i].filename, "wb");
        if (output_file == NULL) {
            printf("Error creating output file '%s'.\n", entries[i].filename);
            continue;
        }

        fseek(input_file, entries[i].offset, SEEK_SET);
        char buffer[1024];
        int bytes_read = fread(buffer, 1, entries[i].filesize, input_file);
        if (bytes_read!= entries[i].filesize) {
            printf("Error reading file data.\n");
            fclose(output_file);
            remove(entries[i].filename);
            continue;
        }

        fwrite(buffer, 1, bytes_read, output_file);
        fclose(output_file);

        printf("Recovered file '%s'.\n", entries[i].filename);
    }

    return 0;
}