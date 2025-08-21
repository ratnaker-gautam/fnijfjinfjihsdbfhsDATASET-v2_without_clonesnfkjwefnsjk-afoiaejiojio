//Falcon2-11B DATASET v1.0 Category: File Synchronizer ; Style: portable
#include <stdio.h>
#include <dirent.h>
#include <sys/stat.h>
#include <errno.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_PATH_LENGTH 256

int compare_directories(const char* cwd, const char* prev_cwd) {
    DIR* dir = opendir(cwd);
    if (!dir) {
        perror("opendir");
        return -1;
    }

    DIR* prev_dir = opendir(prev_cwd);
    if (!prev_dir) {
        perror("opendir");
        closedir(dir);
        return -1;
    }

    struct dirent* current_entry;
    struct stat stat_buffer;
    while ((current_entry = readdir(dir))!= NULL) {
        char current_path[MAX_PATH_LENGTH];
        snprintf(current_path, MAX_PATH_LENGTH, "%s/%s", cwd, current_entry->d_name);

        struct stat current_stat;
        if (stat(current_path, &current_stat) == -1) {
            perror("stat");
            closedir(dir);
            closedir(prev_dir);
            return -1;
        }

        char prev_path[MAX_PATH_LENGTH];
        snprintf(prev_path, MAX_PATH_LENGTH, "%s/%s", prev_cwd, current_entry->d_name);

        struct stat prev_stat;
        if (stat(prev_path, &prev_stat) == -1) {
            perror("stat");
            closedir(dir);
            closedir(prev_dir);
            return -1;
        }

        if (S_ISDIR(current_stat.st_mode)) {
            int ret = compare_directories(current_path, prev_path);
            if (ret!= 0) {
                closedir(dir);
                closedir(prev_dir);
                return ret;
            }
        } else if (S_ISREG(current_stat.st_mode) && S_ISREG(prev_stat.st_mode)) {
            if (stat_buffer.st_mtime!= prev_stat.st_mtime) {
                printf("%s %s (%s)\n", current_entry->d_name, ctime(&stat_buffer.st_mtime), ctime(&prev_stat.st_mtime));
            }
        } else {
            printf("Unhandled file type %s (%s)\n", current_entry->d_name, ctime(&stat_buffer.st_mtime));
        }
    }

    closedir(dir);
    closedir(prev_dir);

    return 0;
}

int main(int argc, char** argv) {
    if (argc!= 3) {
        fprintf(stderr, "Usage: %s <current_dir> <previous_dir>\n", argv[0]);
        return 1;
    }

    const char* cwd = argv[1];
    const char* prev_cwd = argv[2];

    if (compare_directories(cwd, prev_cwd)!= 0) {
        return 1;
    }

    return 0;
}