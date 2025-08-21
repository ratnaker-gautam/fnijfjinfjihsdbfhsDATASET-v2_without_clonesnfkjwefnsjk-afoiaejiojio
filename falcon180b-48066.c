//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LENGTH 256
#define MAX_FILE_SIZE 1024 * 1024 * 10 // 10 MB

typedef struct {
    char file_name[MAX_FILE_NAME_LENGTH];
    unsigned char *data;
    int data_size;
} FileEntry;

void read_file_entries(FILE *input_file, FileEntry *entries, int max_entries) {
    int num_entries = 0;
    while (num_entries < max_entries && fread(&entries[num_entries], sizeof(FileEntry), 1, input_file) == 1) {
        num_entries++;
    }
}

int write_file(const char *file_name, unsigned char *data, int data_size) {
    FILE *output_file = fopen(file_name, "wb");
    if (output_file == NULL) {
        printf("Error: could not open output file '%s'\n", file_name);
        return 1;
    }
    fwrite(data, 1, data_size, output_file);
    fclose(output_file);
    printf("File '%s' written successfully.\n", file_name);
    return 0;
}

int main() {
    FILE *input_file = fopen("recovered_files.bin", "rb");
    if (input_file == NULL) {
        printf("Error: could not open input file'recovered_files.bin'\n");
        return 1;
    }

    FileEntry entries[MAX_FILE_NAME_LENGTH];
    int num_entries = 0;
    read_file_entries(input_file, entries, MAX_FILE_NAME_LENGTH);
    fclose(input_file);

    if (num_entries == 0) {
        printf("No files found in input file.\n");
        return 0;
    }

    for (int i = 0; i < num_entries; i++) {
        printf("File %d: %s\n", i + 1, entries[i].file_name);
        write_file(entries[i].file_name, entries[i].data, entries[i].data_size);
    }

    return 0;
}