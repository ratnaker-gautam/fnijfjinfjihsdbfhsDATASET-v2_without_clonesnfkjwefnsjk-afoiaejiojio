//Falcon-180B DATASET v1.0 Category: Disk space analyzer ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>

#define MAX_PATH_LEN 1024

typedef struct {
    char path[MAX_PATH_LEN];
    unsigned long long size;
} FileInfo;

void get_file_info(const char *path, FileInfo *file_info) {
    struct stat stat_buf;
    if (stat(path, &stat_buf)!= 0) {
        printf("Error: cannot get file info for %s\n", path);
        exit(1);
    }

    file_info->size = stat_buf.st_size;
    strncpy(file_info->path, path, MAX_PATH_LEN);
}

void print_file_info(const FileInfo *file_info) {
    printf("%-40s %10llu bytes\n", file_info->path, file_info->size);
}

void print_total_size(unsigned long long total_size) {
    printf("\nTotal size: %llu bytes\n", total_size);
}

int main(int argc, char **argv) {
    if (argc!= 2) {
        printf("Usage: %s <directory>\n", argv[0]);
        exit(1);
    }

    DIR *dir = opendir(argv[1]);
    if (dir == NULL) {
        printf("Error: cannot open directory %s\n", argv[1]);
        exit(1);
    }

    unsigned long long total_size = 0;
    FileInfo file_info;

    while ((readdir(dir))!= NULL) {
        char path[MAX_PATH_LEN];
        snprintf(path, MAX_PATH_LEN, "%s/%s", argv[1], readdir(dir)->d_name);

        get_file_info(path, &file_info);
        print_file_info(&file_info);
        total_size += file_info.size;
    }

    closedir(dir);
    print_total_size(total_size);

    return 0;
}