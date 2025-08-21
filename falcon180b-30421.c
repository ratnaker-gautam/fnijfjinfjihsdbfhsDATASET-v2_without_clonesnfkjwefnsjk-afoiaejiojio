//Falcon-180B DATASET v1.0 Category: Disk space analyzer ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/statvfs.h>

typedef struct {
    char *path;
    size_t size;
} File;

void read_dir(const char *path, int depth, size_t *total_size) {
    DIR *dir = opendir(path);
    if (!dir) {
        perror("opendir");
        return;
    }

    struct dirent *ent;
    while ((ent = readdir(dir))!= NULL) {
        char full_path[1024];
        snprintf(full_path, sizeof(full_path), "%s/%s", path, ent->d_name);

        struct statvfs statvfs_buf;
        if (statvfs(full_path, &statvfs_buf) == -1) {
            perror("statvfs");
            continue;
        }

        size_t dir_size = statvfs_buf.f_blocks * statvfs_buf.f_frsize;
        *total_size += dir_size;

        if (depth > 0) {
            printf("%*s%s (%zu bytes)\n", depth * 2, "", ent->d_name, dir_size);
        }
    }

    closedir(dir);
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <directory>\n", argv[0]);
        return 1;
    }

    size_t total_size = 0;
    read_dir(argv[1], 0, &total_size);

    printf("Total size: %zu bytes\n", total_size);

    return 0;
}