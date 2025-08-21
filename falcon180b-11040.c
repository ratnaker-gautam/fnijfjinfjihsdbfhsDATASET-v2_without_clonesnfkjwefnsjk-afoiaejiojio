//Falcon-180B DATASET v1.0 Category: File Synchronizer ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ftw.h>

#define MAX_PATH_LENGTH 1024

typedef struct {
    char path[MAX_PATH_LENGTH];
    int is_file;
} FileInfo;

void process_file(const char *file_path, const struct stat *file_stat, int file_type, void *data) {
    FileInfo *file_info = (FileInfo *) data;
    strncpy(file_info->path, file_path, MAX_PATH_LENGTH);
    file_info->is_file = (file_type == FTW_F);
}

void synchronize_files(const char *source_path, const char *destination_path) {
    FileInfo source_file_info = { { '\0' }, false };
    FileInfo destination_file_info = { { '\0' }, false };
    nftw(source_path, process_file, 20, &source_file_info);
    nftw(destination_path, process_file, 20, &destination_file_info);

    FILE *source_file = NULL;
    FILE *destination_file = NULL;
    char buffer[1024];
    size_t bytes_read;

    for (int i = 0; i < source_file_info.is_file; i++) {
        if (strcmp(source_file_info.path, destination_file_info.path) == 0) {
            source_file = fopen(source_file_info.path, "rb");
            destination_file = fopen(destination_file_info.path, "wb");

            while ((bytes_read = fread(buffer, 1, sizeof(buffer), source_file))!= 0) {
                fwrite(buffer, 1, bytes_read, destination_file);
            }

            fclose(source_file);
            fclose(destination_file);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 4) {
        printf("Usage: %s [source_path] [destination_path]\n", argv[0]);
        return 1;
    }

    synchronize_files(argv[1], argv[2]);

    return 0;
}