//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>

#define MAX_PATH 1024

typedef struct {
    char path[MAX_PATH];
    int is_file;
} FileInfo;

void backup_file(const char* source_path, const char* dest_path) {
    FILE* source_file = fopen(source_path, "rb");
    if (source_file == NULL) {
        printf("Error opening source file: %s\n", source_path);
        return;
    }

    FILE* dest_file = fopen(dest_path, "wb");
    if (dest_file == NULL) {
        printf("Error opening destination file: %s\n", dest_path);
        fclose(source_file);
        return;
    }

    char buffer[4096];
    size_t bytes_read;

    while ((bytes_read = fread(buffer, sizeof(char), sizeof(buffer), source_file)) > 0) {
        fwrite(buffer, sizeof(char), bytes_read, dest_file);
    }

    fclose(source_file);
    fclose(dest_file);
}

void backup_directory(const char* source_path, const char* dest_path) {
    DIR* dir = opendir(source_path);
    if (dir == NULL) {
        printf("Error opening source directory: %s\n", source_path);
        return;
    }

    char path[MAX_PATH];
    while (readdir(dir)!= NULL) {
        snprintf(path, MAX_PATH, "%s/%s", source_path, readdir(dir)->d_name);
        struct stat file_stat;
        stat(path, &file_stat);

        if (file_stat.st_mode & S_IFDIR) {
            snprintf(path, MAX_PATH, "%s/%s", dest_path, readdir(dir)->d_name);
            mkdir(path, 0755);
            backup_directory(path, path);
        } else {
            backup_file(path, path);
        }
    }

    closedir(dir);
}

int main(int argc, char* argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <source_directory> <destination_directory>\n", argv[0]);
        return 1;
    }

    backup_directory(argv[1], argv[2]);

    return 0;
}