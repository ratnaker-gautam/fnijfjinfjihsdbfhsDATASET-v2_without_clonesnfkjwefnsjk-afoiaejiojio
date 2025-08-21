//Falcon-180B DATASET v1.0 Category: Disk space analyzer ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

#define MAX_PATH_LEN 1024

typedef struct {
    char path[MAX_PATH_LEN];
    unsigned long long size;
} FileInfo;

void get_file_info(const char* path, FileInfo* file_info) {
    struct stat stat_buf;
    if (stat(path, &stat_buf)!= 0) {
        file_info->size = 0;
        strcpy(file_info->path, "Error: Could not stat file");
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

void print_file_info(const FileInfo* file_info) {
    printf("%30s %10llu bytes\n", file_info->path, file_info->size);
}

int main(int argc, char** argv) {
    if (argc!= 2) {
        printf("Usage: %s <directory>\n", argv[0]);
        return 1;
    }

    DIR* dir = opendir(argv[1]);
    if (dir == NULL) {
        printf("Error: Could not open directory '%s'\n", argv[1]);
        return 1;
    }

    FileInfo file_info_array[1024];
    int num_files = 0;

    struct dirent* dirent;
    while ((dirent = readdir(dir))!= NULL) {
        if (num_files >= 1024) {
            printf("Error: Too many files in directory\n");
            closedir(dir);
            return 1;
        }

        char path[MAX_PATH_LEN];
        snprintf(path, MAX_PATH_LEN, "%s/%s", argv[1], dirent->d_name);

        get_file_info(path, &file_info_array[num_files]);
        num_files++;
    }

    closedir(dir);

    qsort(file_info_array, num_files, sizeof(FileInfo), compare_file_info);

    for (int i = 0; i < num_files; i++) {
        print_file_info(&file_info_array[i]);
    }

    return 0;
}