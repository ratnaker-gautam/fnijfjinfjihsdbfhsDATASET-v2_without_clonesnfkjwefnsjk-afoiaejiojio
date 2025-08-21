//Falcon-180B DATASET v1.0 Category: Disk space analyzer ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/statvfs.h>

#define MAX_PATH 1024
#define DELIMITER " "

typedef struct {
    char path[MAX_PATH];
    unsigned long long size;
} FileInfo;

void get_file_info(const char *path, FileInfo *file_info) {
    struct statvfs statvfs_buf;
    if (statvfs(path, &statvfs_buf) == -1) {
        fprintf(stderr, "Error getting file info for %s\n", path);
        exit(1);
    }
    file_info->size = statvfs_buf.f_blocks * statvfs_buf.f_frsize;
    strncpy(file_info->path, path, MAX_PATH);
}

void print_file_info(FileInfo *file_info) {
    printf("%-50s %10llu\n", file_info->path, file_info->size);
}

void print_header() {
    printf("File Name" DELIMITER "Size (bytes)\n");
}

void print_total(FileInfo *file_info, int count) {
    printf("\nTotal: %10llu\n", file_info->size * count);
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <directory>\n", argv[0]);
        exit(1);
    }

    DIR *dir = opendir(argv[1]);
    if (dir == NULL) {
        fprintf(stderr, "Error opening directory %s\n", argv[1]);
        exit(1);
    }

    FileInfo file_info;
    int count = 0;

    print_header();

    while ((struct dirent *) readdir(dir)!= NULL) {
        if (count >= 100) {
            printf("\nOnly showing the first 100 files.\n");
            break;
        }
        char path[MAX_PATH];
        snprintf(path, MAX_PATH, "%s/%s", argv[1], ((struct dirent *) readdir(dir))->d_name);
        get_file_info(path, &file_info);
        print_file_info(&file_info);
        count++;
    }

    closedir(dir);
    print_total(&file_info, count);

    return 0;
}