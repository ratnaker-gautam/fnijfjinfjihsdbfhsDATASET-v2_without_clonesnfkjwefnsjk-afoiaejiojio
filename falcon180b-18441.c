//Falcon-180B DATASET v1.0 Category: File Synchronizer ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

void synchronize_files(char* source_dir, char* dest_dir) {
    DIR* source_dir_ptr = opendir(source_dir);
    DIR* dest_dir_ptr = opendir(dest_dir);

    if (source_dir_ptr == NULL || dest_dir_ptr == NULL) {
        printf("Error: Invalid directory path.\n");
        exit(1);
    }

    struct dirent* dir_entry;
    while ((dir_entry = readdir(source_dir_ptr))!= NULL) {
        char file_path[256];
        sprintf(file_path, "%s/%s", source_dir, dir_entry->d_name);

        struct stat file_stat;
        stat(file_path, &file_stat);

        char dest_file_path[256];
        sprintf(dest_file_path, "%s/%s", dest_dir, dir_entry->d_name);

        struct stat dest_file_stat;
        stat(dest_file_path, &dest_file_stat);

        if (S_ISREG(file_stat.st_mode) && S_ISREG(dest_file_stat.st_mode)) {
            if (file_stat.st_mtime > dest_file_stat.st_mtime) {
                printf("Copying %s from %s to %s...\n", dir_entry->d_name, source_dir, dest_dir);
                copy_file(file_path, dest_file_path);
            }
        }
    }

    closedir(source_dir_ptr);
    closedir(dest_dir_ptr);
}

void copy_file(char* source_path, char* dest_path) {
    FILE* source_file = fopen(source_path, "rb");
    FILE* dest_file = fopen(dest_path, "wb");

    if (source_file == NULL || dest_file == NULL) {
        printf("Error: Failed to open file.\n");
        exit(1);
    }

    char buffer[BUFFER_SIZE];
    int bytes_read;

    while ((bytes_read = fread(buffer, 1, BUFFER_SIZE, source_file)) > 0) {
        fwrite(buffer, 1, bytes_read, dest_file);
    }

    fclose(source_file);
    fclose(dest_file);
}

int main(int argc, char* argv[]) {
    if (argc!= 4) {
        printf("Usage: %s <source_dir> <dest_dir>\n", argv[0]);
        exit(1);
    }

    char* source_dir = argv[1];
    char* dest_dir = argv[2];

    synchronize_files(source_dir, dest_dir);

    return 0;
}