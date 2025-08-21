//Falcon-180B DATASET v1.0 Category: Disk space analyzer ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

void print_usage(char *prog_name) {
    fprintf(stderr, "Usage: %s [directory]\n", prog_name);
    exit(1);
}

int is_directory(const char *path) {
    struct stat st;
    if (stat(path, &st) == -1) {
        return 0;
    }
    return S_ISDIR(st.st_mode);
}

void analyze_directory(const char *dir_path) {
    DIR *dir;
    struct dirent *ent;
    if ((dir = opendir(dir_path)) == NULL) {
        perror("");
        exit(1);
    }

    while ((ent = readdir(dir))!= NULL) {
        char path[1024];
        snprintf(path, sizeof(path), "%s/%s", dir_path, ent->d_name);

        if (is_directory(path)) {
            analyze_directory(path);
        } else {
            struct stat st;
            if (stat(path, &st) == -1) {
                perror("");
                exit(1);
            }
            printf("%10lu %s\n", st.st_size, ent->d_name);
        }
    }

    closedir(dir);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        print_usage(argv[0]);
    }

    char *dir_path = argv[1];
    if (access(dir_path, F_OK) == -1) {
        perror("");
        exit(1);
    }

    analyze_directory(dir_path);

    return 0;
}