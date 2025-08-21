//MISTRAL-7B DATASET v1.0 Category: Disk space analyzer ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <dirent.h>
#include <sys/stat.h>
#include <time.h>

#define BUFFER_SIZE 1024
#define MIN_FILE_SIZE 10

struct FileStats {
    char name[256];
    off_t size;
    time_t last_accessed;
};

typedef struct FileStats FileStats;

void get_file_stats(const char *path, FileStats *stats) {
    struct stat file_stat;

    if (stat(path, &file_stat) == -1) {
        perror("Error getting file stats");
        exit(EXIT_FAILURE);
    }

    strcpy(stats->name, path);
    stats->size = file_stat.st_size;
    stats->last_accessed = file_stat.st_atime;
}

void print_stats(const FileStats *stats) {
    printf("\n%s\nSize: %llu bytes\nLast accessed: %s", stats->name, stats->size, ctime(&stats->last_accessed));
}

void process_directory(const char *path, int *total_size, int *num_files) {
    DIR *dir;
    struct dirent *entry;
    FileStats file_stats;

    if (!(dir = opendir(path))) {
        perror("Error opening directory");
        exit(EXIT_FAILURE);
    }

    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_type == DT_REG) {
            char full_path[BUFFER_SIZE];
            snprintf(full_path, BUFFER_SIZE, "%s/%s", path, entry->d_name);

            get_file_stats(full_path, &file_stats);

            if (file_stats.size >= MIN_FILE_SIZE) {
                *total_size += file_stats.size;
                *num_files += 1;
                print_stats(&file_stats);
            }

            free(file_stats.name);
        }
    }

    closedir(dir);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <directory>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    char cwd[BUFFER_SIZE];
    getcwd(cwd, BUFFER_SIZE);

    int total_size = 0;
    int num_files = 0;

    printf("\n~*~ Dreamy Disk Explorer ~*~\n");
    printf("--------------------------------------------------\n");

    process_directory(argv[1], &total_size, &num_files);

    printf("\nTotal size of files: %llu bytes\nNumber of files: %d\n", total_size, num_files);

    return EXIT_SUCCESS;
}