//Falcon-180B DATASET v1.0 Category: Disk space analyzer ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>

#define MAX_PATH 1024
#define BUF_SIZE 1024

typedef struct {
    char path[MAX_PATH];
    off_t size;
} file_t;

void scan_dir(const char *path, void (*callback)(const char *, off_t)) {
    DIR *dir = opendir(path);
    if (dir == NULL) {
        perror("opendir");
        return;
    }

    struct dirent *ent;
    while ((ent = readdir(dir))!= NULL) {
        char full_path[MAX_PATH];
        snprintf(full_path, MAX_PATH, "%s/%s", path, ent->d_name);

        struct stat st;
        if (stat(full_path, &st) == -1) {
            perror("stat");
            continue;
        }

        if (S_ISDIR(st.st_mode)) {
            scan_dir(full_path, callback);
        } else {
            file_t file = {.path = full_path,.size = st.st_size};
            callback(file.path, file.size);
        }
    }

    closedir(dir);
}

void print_file(const char *path, off_t size) {
    printf("%s - %jd bytes\n", path, size);
}

void print_total(off_t total) {
    printf("Total: %jd bytes\n", total);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s [directory]\n", argv[0]);
        return 1;
    }

    off_t total_size = 0;
    scan_dir(argv[1], print_file);

    printf("\n");
    print_total(total_size);

    return 0;
}