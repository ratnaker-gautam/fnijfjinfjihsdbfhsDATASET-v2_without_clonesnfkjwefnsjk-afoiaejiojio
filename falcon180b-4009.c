//Falcon-180B DATASET v1.0 Category: Disk space analyzer ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

#define MAX_PATH 1024

typedef struct {
    char path[MAX_PATH];
    unsigned long long size;
} FileInfo;

void get_file_info(const char* path, FileInfo* file_info) {
    struct stat stat_buf;
    if (stat(path, &stat_buf)!= 0) {
        file_info->size = 0;
        strcpy(file_info->path, "Error");
        return;
    }

    file_info->size = stat_buf.st_size;
    strcpy(file_info->path, path);
}

int compare_file_info(const void* a, const void* b) {
    const FileInfo* file_info_a = (const FileInfo*)a;
    const FileInfo* file_info_b = (const FileInfo*)b;

    return (int)(file_info_a->size - file_info_b->size);
}

void print_file_info(const FileInfo* file_info, int num_files, int total_size) {
    printf("%-40s %10lu\n", file_info->path, file_info->size);
}

int main(int argc, char** argv) {
    if (argc!= 2) {
        printf("Usage: %s <directory>\n", argv[0]);
        return 1;
    }

    DIR* dir = opendir(argv[1]);
    if (dir == NULL) {
        printf("Error opening directory.\n");
        return 1;
    }

    int num_files = 0;
    unsigned long long total_size = 0;

    FileInfo files[100];
    memset(files, 0, sizeof(files));

    struct dirent* dirent;
    while ((dirent = readdir(dir))!= NULL) {
        if (num_files >= 100) {
            printf("Too many files.\n");
            break;
        }

        char path[MAX_PATH];
        snprintf(path, MAX_PATH, "%s/%s", argv[1], dirent->d_name);

        get_file_info(path, &files[num_files]);
        num_files++;
    }

    closedir(dir);

    qsort(files, num_files, sizeof(FileInfo), compare_file_info);

    for (int i = 0; i < num_files; i++) {
        print_file_info(&files[i], num_files, total_size);
        total_size += files[i].size;
    }

    printf("\nTotal size: %llu bytes\n", total_size);

    return 0;
}