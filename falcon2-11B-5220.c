//Falcon2-11B DATASET v1.0 Category: Disk space analyzer ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <dirent.h>
#include <sys/types.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <directory>\n", argv[0]);
        exit(1);
    }

    DIR *dir;
    struct dirent *entry;
    struct stat st;

    if (mkdir("analyze", 0755) < 0) {
        perror("mkdir");
        exit(1);
    }

    dir = opendir(argv[1]);
    if (!dir) {
        perror("opendir");
        exit(1);
    }

    while ((entry = readdir(dir))!= NULL) {
        if (entry->d_name[0] == '.')
            continue;

        if (stat(entry->d_name, &st) < 0) {
            perror("stat");
            exit(1);
        }

        if (S_ISDIR(st.st_mode)) {
            char *path = malloc(strlen(argv[1]) + strlen(entry->d_name) + 2);
            snprintf(path, sizeof(path), "%s/%s", argv[1], entry->d_name);
            analyze_dir(path);
            free(path);
        }
    }

    closedir(dir);

    return 0;
}

void analyze_dir(const char *path) {
    char *current_path = malloc(strlen(path) + 1);
    strcpy(current_path, path);

    struct stat st;
    if (stat(current_path, &st) < 0) {
        perror("stat");
        exit(1);
    }

    if (S_ISDIR(st.st_mode)) {
        char *new_path = malloc(strlen(current_path) + 1);
        strcpy(new_path, current_path);
        new_path[strlen(current_path)] = '/';

        analyze_dir(new_path);

        free(new_path);
    } else {
        printf("%s\n", current_path);
    }

    free(current_path);
}