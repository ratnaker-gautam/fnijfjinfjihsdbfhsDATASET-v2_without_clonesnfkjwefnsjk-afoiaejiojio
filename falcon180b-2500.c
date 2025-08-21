//Falcon-180B DATASET v1.0 Category: File Synchronizer ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>

#define MAX_PATH 1024
#define BUFFER_SIZE 1024*1024

typedef struct {
    char path[MAX_PATH];
    int is_file;
    time_t mtime;
} FileInfo;

int compare_mtime(const void *a, const void *b) {
    const FileInfo *file_a = (const FileInfo *)a;
    const FileInfo *file_b = (const FileInfo *)b;
    return difftime(file_a->mtime, file_b->mtime);
}

void print_file_info(const FileInfo *file_info) {
    if (file_info->is_file) {
        printf("File: %s\n", file_info->path);
    } else {
        printf("Directory: %s\n", file_info->path);
    }
    printf("Last modified: %s\n", ctime(&file_info->mtime));
}

void scan_directory(const char *dir_path, void (*callback)(const FileInfo *)) {
    DIR *dir = opendir(dir_path);
    if (dir == NULL) {
        printf("Error: Failed to open directory %s\n", dir_path);
        return;
    }

    struct dirent *ent;
    while ((ent = readdir(dir))!= NULL) {
        char path[MAX_PATH];
        snprintf(path, MAX_PATH, "%s/%s", dir_path, ent->d_name);

        struct stat st;
        if (stat(path, &st)!= 0) {
            printf("Error: Failed to stat %s\n", path);
            continue;
        }

        FileInfo file_info = {
           .path = path,
           .is_file = S_ISREG(st.st_mode),
           .mtime = st.st_mtime
        };

        callback(&file_info);
    }

    closedir(dir);
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s source_directory target_directory\n", argv[0]);
        return 1;
    }

    char source_dir[MAX_PATH];
    char target_dir[MAX_PATH];

    snprintf(source_dir, MAX_PATH, "%s", argv[1]);
    snprintf(target_dir, MAX_PATH, "%s", argv[2]);

    scan_directory(source_dir, &print_file_info);

    return 0;
}