//Falcon-180B DATASET v1.0 Category: File Synchronizer ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <fcntl.h>

#define BUF_SIZE 1024

void sync_files(char* source_dir, char* dest_dir) {
    DIR* dir = opendir(source_dir);
    struct dirent* ent;
    char dest_path[256];

    while ((ent = readdir(dir))!= NULL) {
        if (ent->d_type == DT_REG) {
            sprintf(dest_path, "%s/%s", dest_dir, ent->d_name);
            sync_file(source_dir, dest_path);
        }
    }

    closedir(dir);
}

void sync_file(char* source_path, char* dest_path) {
    FILE* source_file = fopen(source_path, "r");
    FILE* dest_file = fopen(dest_path, "w");

    if (source_file == NULL || dest_file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    char buf[BUF_SIZE];
    size_t bytes_read, bytes_written;

    while ((bytes_read = fread(buf, sizeof(char), BUF_SIZE, source_file)) > 0) {
        bytes_written = fwrite(buf, sizeof(char), bytes_read, dest_file);

        if (bytes_written!= bytes_read) {
            printf("Error writing file\n");
            exit(1);
        }
    }

    fclose(source_file);
    fclose(dest_file);
}

int main(int argc, char* argv[]) {
    if (argc!= 4) {
        printf("Usage:./file_sync <source_dir> <dest_dir> <file_name>\n");
        exit(1);
    }

    char* source_dir = argv[1];
    char* dest_dir = argv[2];
    char* file_name = argv[3];

    char source_path[256];
    sprintf(source_path, "%s/%s", source_dir, file_name);

    char dest_path[256];
    sprintf(dest_path, "%s/%s", dest_dir, file_name);

    sync_file(source_path, dest_path);

    printf("File synced successfully\n");

    return 0;
}