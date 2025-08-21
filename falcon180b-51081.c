//Falcon-180B DATASET v1.0 Category: Disk space analyzer ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/stat.h>

#define MAX_DEPTH 100

typedef struct {
    char path[1024];
    unsigned long long size;
} FileInfo;

void print_file_info(FileInfo* file_info, int depth) {
    for (int i = 0; i < depth; i++) {
        printf("  ");
    }
    printf("%s (%lld bytes)\n", file_info->path, file_info->size);
}

void traverse_directory(const char* path, int depth, unsigned long long* total_size) {
    DIR* dir = opendir(path);
    if (dir == NULL) {
        printf("Error: Could not open directory '%s'\n", path);
        return;
    }

    struct dirent* ent;
    while ((ent = readdir(dir))!= NULL) {
        char full_path[1024];
        sprintf(full_path, "%s/%s", path, ent->d_name);

        struct stat stat_buf;
        if (stat(full_path, &stat_buf)!= 0) {
            printf("Error: Could not stat file '%s'\n", full_path);
            continue;
        }

        if (S_ISDIR(stat_buf.st_mode)) {
            if (depth < MAX_DEPTH) {
                traverse_directory(full_path, depth + 1, total_size);
            }
        } else {
            FileInfo file_info;
            sprintf(file_info.path, "%s", full_path);
            file_info.size = stat_buf.st_size;

            print_file_info(&file_info, depth);
            *total_size += file_info.size;
        }
    }

    closedir(dir);
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <directory>\n", argv[0]);
        return 1;
    }

    unsigned long long total_size = 0;
    traverse_directory(argv[1], 0, &total_size);

    printf("Total size of '%s': %lld bytes\n", argv[1], total_size);

    return 0;
}