//Falcon-180B DATASET v1.0 Category: Disk space analyzer ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#define MAX_DEPTH 100
#define MAX_PATH_LENGTH 1024

typedef struct {
    char path[MAX_PATH_LENGTH];
    struct dirent dirent;
    struct stat stat_buf;
} FileInfo;

void print_file_info(FileInfo *file_info, int depth) {
    for (int i = 0; i < depth; i++) {
        printf("   ");
    }
    printf("%s (%d bytes)\n", file_info->path, file_info->stat_buf.st_size);
}

void traverse_directory(const char *path, int depth) {
    DIR *dir = opendir(path);
    if (dir == NULL) {
        printf("Error opening directory: %s\n", path);
        return;
    }

    FileInfo file_info;
    while ((readdir(dir))!= NULL) {
        if (file_info.dirent.d_type == DT_DIR) {
            if (depth < MAX_DEPTH) {
                strcat(file_info.path, "/");
                strcat(file_info.path, file_info.dirent.d_name);
                traverse_directory(file_info.path, depth + 1);
            }
        } else {
            printf("Processing file: %s\n", file_info.dirent.d_name);
            strcat(file_info.path, "/");
            strcat(file_info.path, file_info.dirent.d_name);
            if (stat(file_info.path, &file_info.stat_buf)!= 0) {
                printf("Error getting file info for: %s\n", file_info.path);
            } else {
                print_file_info(&file_info, depth);
            }
        }
    }

    closedir(dir);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <directory_path>\n", argv[0]);
        return 1;
    }

    traverse_directory(argv[1], 0);

    return 0;
}