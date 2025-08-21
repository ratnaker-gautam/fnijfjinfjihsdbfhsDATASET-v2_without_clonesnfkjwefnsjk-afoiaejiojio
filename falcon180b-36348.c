//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_SIZE 256
#define MAX_FILE_SIZE (1024 * 1024 * 10) // 10MB

typedef struct {
    char file_name[MAX_FILE_NAME_SIZE];
    int file_size;
    char file_data[MAX_FILE_SIZE];
} FileData;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file_path>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "rb");
    if (file == NULL) {
        printf("Error: Failed to open file.\n");
        return 1;
    }

    FileData file_data;
    memset(&file_data, 0, sizeof(file_data));

    // Read file name
    fseek(file, 0, SEEK_SET);
    fread(&file_data.file_name, 1, MAX_FILE_NAME_SIZE, file);
    file_data.file_name[strcspn(file_data.file_name, "\0")] = '\0';

    // Read file size
    fseek(file, 0, SEEK_SET);
    fread(&file_data.file_size, 4, 1, file);

    // Read file data
    fseek(file, 0, SEEK_SET);
    fread(file_data.file_data, 1, file_data.file_size, file);

    fclose(file);

    // Write data to new file
    FILE *output_file = fopen("recovered_file.txt", "wb");
    if (output_file == NULL) {
        printf("Error: Failed to create output file.\n");
        return 1;
    }

    fwrite(file_data.file_data, 1, file_data.file_size, output_file);
    fclose(output_file);

    printf("File recovered successfully!\n");
    return 0;
}