//MISTRAL-7B DATASET v1.0 Category: Disk space analyzer ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>

#define MAX_FILES 1000
struct file {
    char name[256];
    off_t size;
};

struct file files[MAX_FILES];
off_t total_size = 0;
int num_files = 0;

void analyze_directory(char *path) {
    DIR *dir;
    struct dirent *entry;
    struct stat info;

    if (!(dir = opendir(path))) {
        return;
    }

    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_type == DT_DIR) {
            if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
                continue;
            }
            char new_path[256];
            snprintf(new_path, sizeof(new_path), "%s/%s", path, entry->d_name);
            analyze_directory(new_path);
        } else {
            if (stat(entry->d_name, &info) == -1) {
                perror("stat");
                continue;
            }

            if (num_files >= MAX_FILES) {
                printf("Too many files!\n");
                return;
            }

            strcpy(files[num_files].name, entry->d_name);
            files[num_files].size = info.st_size;
            total_size += info.st_size;
            num_files++;
        }
    }

    closedir(dir);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s <path>\n", argv[0]);
        return 1;
    }

    char path[256];
    strcpy(path, argv[1]);

    analyze_directory(path);

    printf("\nReport from our star-crossed disk analyzer:\n");
    printf("--------------------------------------------\n");

    for (int i = 0; i < num_files; i++) {
        printf("%s: %llu bytes\n", files[i].name, files[i].size);
        total_size -= files[i].size;
    }

    printf("\nTotal disk space used: %llu bytes\n", total_size);

    return 0;
}