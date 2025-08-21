//Falcon-180B DATASET v1.0 Category: File Synchronizer ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    char* filename;
    char* contents;
    size_t length;
} FileData;

void read_file(const char* filename, char** contents, size_t* length) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        *contents = NULL;
        *length = 0;
        return;
    }

    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    rewind(file);

    *contents = malloc(file_size + 1);
    if (!*contents) {
        fclose(file);
        return;
    }

    size_t bytes_read = fread(*contents, 1, file_size, file);
    if (bytes_read!= file_size) {
        free(*contents);
        *contents = NULL;
        *length = 0;
        fclose(file);
        return;
    }

    (*contents)[file_size] = '\0';
    *length = file_size;

    fclose(file);
}

bool compare_files(const FileData* file1, const FileData* file2) {
    if (file1->length!= file2->length) {
        return false;
    }

    return memcmp(file1->contents, file2->contents, file1->length) == 0;
}

void synchronize_files(const char* source_file, const char* target_file) {
    FileData source_data;
    FileData target_data;

    read_file(source_file, &source_data.contents, &source_data.length);
    read_file(target_file, &target_data.contents, &target_data.length);

    if (compare_files(&source_data, &target_data)) {
        printf("Files are already synchronized.\n");
        return;
    }

    if (source_data.length > target_data.length) {
        printf("Copying %s to %s...\n", source_file, target_file);
        write_file(target_file, source_data.contents, source_data.length);
    } else {
        printf("Copying %s to %s...\n", target_file, source_file);
        write_file(source_file, target_data.contents, target_data.length);
    }

    printf("Files synchronized.\n");
}

void write_file(const char* filename, const char* contents, size_t length) {
    FILE* file = fopen(filename, "w");
    if (!file) {
        printf("Could not open file %s for writing.\n", filename);
        return;
    }

    fwrite(contents, 1, length, file);
    fclose(file);
}

int main(int argc, char** argv) {
    if (argc!= 3) {
        printf("Usage: %s <source_file> <target_file>\n", argv[0]);
        return 1;
    }

    synchronize_files(argv[1], argv[2]);

    return 0;
}