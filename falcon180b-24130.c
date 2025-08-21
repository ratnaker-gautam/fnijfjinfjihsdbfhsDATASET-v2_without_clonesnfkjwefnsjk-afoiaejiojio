//Falcon-180B DATASET v1.0 Category: File Synchronizer ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1024

typedef struct {
    char *file_name;
    char *content;
    size_t content_size;
} File;

void read_file(const char *file_path, File *file) {
    FILE *fp = fopen(file_path, "r");
    if (fp == NULL) {
        printf("Error: Failed to open file %s\n", file_path);
        exit(1);
    }

    char buffer[MAX_LINE_SIZE];
    size_t content_size = 0;
    while (fgets(buffer, MAX_LINE_SIZE, fp)!= NULL) {
        content_size += strlen(buffer);
    }

    rewind(fp);
    file->content = malloc(content_size + 1);
    if (file->content == NULL) {
        printf("Error: Failed to allocate memory for file content\n");
        exit(1);
    }

    char *content_ptr = file->content;
    while (fgets(buffer, MAX_LINE_SIZE, fp)!= NULL) {
        strcat(content_ptr, buffer);
        content_ptr += strlen(buffer);
    }
    *content_ptr = '\0';

    fclose(fp);
    file->content_size = content_size;
}

void write_file(const char *file_path, const File *file) {
    FILE *fp = fopen(file_path, "w");
    if (fp == NULL) {
        printf("Error: Failed to open file %s\n", file_path);
        exit(1);
    }

    fwrite(file->content, file->content_size, 1, fp);

    fclose(fp);
}

int main(int argc, char *argv[]) {
    if (argc!= 4) {
        printf("Usage: %s <source_file> <destination_file> <mode>\n", argv[0]);
        printf("Mode:\n");
        printf("-c: Create destination file if it does not exist\n");
        printf("-o: Overwrite destination file if it exists\n");
        printf("-a: Append to destination file\n");
        return 1;
    }

    const char *source_file = argv[1];
    const char *dest_file = argv[2];
    const char *mode = argv[3];

    File source_file_data;
    read_file(source_file, &source_file_data);

    FILE *dest_fp = fopen(dest_file, "a");
    if (dest_fp == NULL) {
        printf("Error: Failed to open file %s\n", dest_file);
        exit(1);
    }

    fseek(dest_fp, 0, SEEK_END);
    size_t dest_file_size = ftell(dest_fp);
    rewind(dest_fp);

    if (strcmp(mode, "-c") == 0) {
        if (dest_file_size == 0) {
            write_file(dest_file, &source_file_data);
        }
    } else if (strcmp(mode, "-o") == 0) {
        if (dest_file_size > 0) {
            ftruncate(fileno(dest_fp), 0);
        }
        write_file(dest_file, &source_file_data);
    } else if (strcmp(mode, "-a") == 0) {
        if (dest_file_size > 0) {
            fseek(dest_fp, dest_file_size - 1, SEEK_SET);
            char last_char = fgetc(dest_fp);
            if (last_char!= '\n') {
                fputc('\n', dest_fp);
            }
        }
        write_file(dest_file, &source_file_data);
    } else {
        printf("Error: Invalid mode specified\n");
        exit(1);
    }

    fclose(dest_fp);
    free(source_file_data.content);

    return 0;
}