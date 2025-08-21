//Falcon-180B DATASET v1.0 Category: Disk space analyzer ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/statvfs.h>

#define BUF_SIZE 1024

typedef struct {
    char name[256];
    unsigned long long size;
} FileInfo;

void get_file_info(const char* path, FileInfo* file_info) {
    struct statvfs statvfs_buf;
    statvfs(path, &statvfs_buf);
    file_info->size = statvfs_buf.f_blocks * statvfs_buf.f_bsize;
    strcpy(file_info->name, path);
}

void print_file_info(FileInfo* file_info) {
    printf("%-256s %llu bytes\n", file_info->name, file_info->size);
}

void print_total_space(unsigned long long total_space) {
    printf("\nTotal space: %llu bytes\n", total_space);
}

int main(int argc, char** argv) {
    if (argc!= 2) {
        printf("Usage: %s <directory>\n", argv[0]);
        return 1;
    }

    DIR* dir;
    struct dirent* ent;
    if ((dir = opendir(argv[1]))!= NULL) {
        unsigned long long total_space = 0;
        while ((ent = readdir(dir))!= NULL) {
            char path[1024];
            sprintf(path, "%s/%s", argv[1], ent->d_name);
            FileInfo file_info;
            get_file_info(path, &file_info);
            print_file_info(&file_info);
            total_space += file_info.size;
        }
        print_total_space(total_space);
        closedir(dir);
    } else {
        perror("");
        return 1;
    }

    return 0;
}