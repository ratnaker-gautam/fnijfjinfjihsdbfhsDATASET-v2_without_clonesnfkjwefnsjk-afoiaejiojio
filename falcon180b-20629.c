//Falcon-180B DATASET v1.0 Category: Disk space analyzer ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#define MAX_PATH 1024

struct file_info {
    char name[MAX_PATH];
    unsigned long size;
};

void get_file_info(const char* path, struct file_info* info) {
    struct stat st;
    stat(path, &st);
    info->size = st.st_size;
    strncpy(info->name, path, MAX_PATH - 1);
    info->name[MAX_PATH - 1] = '\0';
}

void print_file_info(const struct file_info* info) {
    printf("%s (%lu bytes)\n", info->name, info->size);
}

void print_directory_info(const char* path) {
    DIR* dir;
    struct dirent* ent;
    dir = opendir(path);

    if (dir == NULL) {
        printf("Error: could not open directory '%s'\n", path);
        return;
    }

    while ((ent = readdir(dir))!= NULL) {
        struct file_info file_info;
        char full_path[MAX_PATH];
        snprintf(full_path, MAX_PATH, "%s/%s", path, ent->d_name);
        get_file_info(full_path, &file_info);
        print_file_info(&file_info);
    }

    closedir(dir);
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s directory\n", argv[0]);
        return 1;
    }

    print_directory_info(argv[1]);
    return 0;
}