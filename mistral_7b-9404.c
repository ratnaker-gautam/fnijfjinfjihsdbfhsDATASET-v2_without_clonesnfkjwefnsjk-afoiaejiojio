//MISTRAL-7B DATASET v1.0 Category: Data recovery tool ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE (1024 * 1024)
#define BUF_SIZE 512

typedef struct {
    char name[256];
    char data[MAX_FILE_SIZE];
} FileData;

void read_file(FILE *file, FileData *data) {
    fseek(file, 0, SEEK_SET);
    fgets(data->name, sizeof(data->name), file);
    fread(data->data, sizeof(char), MAX_FILE_SIZE, file);
}

void write_file(FILE *file, const FileData *data) {
    fseek(file, 0, SEEK_SET);
    fwrite(data->name, sizeof(char), strlen(data->name), file);
    fwrite(data->data, sizeof(char), sizeof(data->data), file);
}

int main() {
    FILE *input_file, *output_file;
    FileData file_data;

    input_file = fopen("input.dat", "rb");
    if (input_file == NULL) {
        fprintf(stderr, "Error opening input file.\n");
        return 1;
    }

    output_file = fopen("output.dat", "wb");
    if (output_file == NULL) {
        fprintf(stderr, "Error opening output file.\n");
        fclose(input_file);
        return 1;
    }

    while (fread(&file_data, sizeof(FileData), 1, input_file) > 0) {
        printf("Recovered file: %s\n", file_data.name);
        write_file(output_file, &file_data);
    }

    fclose(input_file);
    fclose(output_file);

    printf("Data recovery completed successfully!\n");

    return 0;
}