//Falcon-180B DATASET v1.0 Category: Disk space analyzer ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <string.h>
#include <sys/statvfs.h>

#define BUF_SIZE 1024

typedef struct {
    char name[256];
    unsigned long long size;
} FileInfo;

void read_dir(const char* path, void(*callback)(FileInfo*)) {
    DIR* dir = opendir(path);
    if (dir == NULL) {
        printf("Error: cannot open directory '%s'\n", path);
        return;
    }

    char buf[BUF_SIZE];
    while (readdir_r(dir, buf, &buf[BUF_SIZE - 1])!= 0) {
        FileInfo fileInfo;
        strcpy(fileInfo.name, buf);
        fileInfo.size = 0;

        callback(&fileInfo);
    }

    closedir(dir);
}

unsigned long long get_dir_size(const char* path) {
    unsigned long long size = 0;

    struct statvfs buf;
    if (statvfs(path, &buf) == 0) {
        size = buf.f_blocks * buf.f_frsize;
    }

    return size;
}

void print_file_info(FileInfo* fileInfo) {
    printf("%-40s %10llu bytes\n", fileInfo->name, fileInfo->size);
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <directory>\n", argv[0]);
        return 1;
    }

    char* directory = argv[1];
    unsigned long long directorySize = get_dir_size(directory);

    printf("Directory size: %llu bytes\n", directorySize);

    read_dir(directory, print_file_info);

    return 0;
}