//Falcon-180B DATASET v1.0 Category: Disk space analyzer ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/statvfs.h>

#define MAX_PATH 1024

typedef struct {
    char path[MAX_PATH];
    unsigned long long total_space;
    unsigned long long used_space;
    unsigned long long free_space;
} disk_space_t;

void print_disk_space(disk_space_t* disk_space) {
    printf("Path: %s\n", disk_space->path);
    printf("Total space: %llu bytes\n", disk_space->total_space);
    printf("Used space: %llu bytes\n", disk_space->used_space);
    printf("Free space: %llu bytes\n", disk_space->free_space);
    printf("\n");
}

void get_disk_space(const char* path, disk_space_t* disk_space) {
    struct statvfs buf;
    if (statvfs(path, &buf) == 0) {
        disk_space->total_space = buf.f_blocks * buf.f_frsize;
        disk_space->used_space = buf.f_blocks - buf.f_bfree;
        disk_space->free_space = buf.f_bfree * buf.f_frsize;
    } else {
        printf("Error: Failed to get disk space for '%s'\n", path);
    }
}

void analyze_disk_space(const char* path) {
    DIR* dir = opendir(path);
    if (dir == NULL) {
        printf("Error: Failed to open directory '%s'\n", path);
        return;
    }

    disk_space_t root_space;
    get_disk_space(path, &root_space);

    while ((struct dirent*)readdir(dir)!= NULL) {
        char subdir_path[MAX_PATH];
        snprintf(subdir_path, MAX_PATH, "%s/%s", path, ((struct dirent*)readdir(dir))->d_name);

        disk_space_t subdir_space;
        get_disk_space(subdir_path, &subdir_space);

        printf("Directory: %s\n", subdir_path);
        print_disk_space(&subdir_space);
    }

    closedir(dir);
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <directory>\n", argv[0]);
        return 1;
    }

    analyze_disk_space(argv[1]);

    return 0;
}