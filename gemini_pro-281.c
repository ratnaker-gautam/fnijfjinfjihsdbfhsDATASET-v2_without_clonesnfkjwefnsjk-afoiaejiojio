//GEMINI-pro DATASET v1.0 Category: Disk space analyzer ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <dirent.h>
#include <string.h>
#include <limits.h>
#include <time.h>

// Define the maximum length of a file path
#define MAX_PATH_LENGTH 1024

// Define the structure to store file information
typedef struct file_info {
    char path[MAX_PATH_LENGTH];
    long size;
    time_t last_modified;
} file_info;

// Define the function to compare two file_info structures by size
int compare_file_info_by_size(const void *a, const void *b) {
    const file_info *fa = (const file_info *)a;
    const file_info *fb = (const file_info *)b;
    return (fa->size - fb->size);
}

// Define the function to recursively traverse a directory and collect file information
void scan_directory(const char *path, file_info **files, int *num_files) {
    DIR *dir = opendir(path);
    if (dir == NULL) {
        perror("opendir");
        return;
    }

    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        char full_path[MAX_PATH_LENGTH];
        snprintf(full_path, sizeof(full_path), "%s/%s", path, entry->d_name);

        struct stat st;
        if (stat(full_path, &st) == -1) {
            perror("stat");
            continue;
        }

        if (S_ISDIR(st.st_mode)) {
            scan_directory(full_path, files, num_files);
        } else {
            file_info *file = malloc(sizeof(file_info));
            if (file == NULL) {
                perror("malloc");
                continue;
            }

            strcpy(file->path, full_path);
            file->size = st.st_size;
            file->last_modified = st.st_mtime;

            files[*num_files] = file;
            (*num_files)++;
        }
    }

    closedir(dir);
}

// Define the function to print the file information
void print_file_info(const file_info *file) {
    printf("%s: %ld bytes, last modified on %s", file->path, file->size, ctime(&file->last_modified));
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <directory>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Allocate an array to store the file information
    file_info **files = malloc(sizeof(file_info *) * LONG_MAX);
    if (files == NULL) {
        perror("malloc");
        return EXIT_FAILURE;
    }

    // Initialize the number of files to 0
    int num_files = 0;

    // Scan the specified directory
    scan_directory(argv[1], files, &num_files);

    // Sort the file information by size
    qsort(files, num_files, sizeof(file_info *), compare_file_info_by_size);

    // Print the file information
    for (int i = 0; i < num_files; i++) {
        print_file_info(files[i]);
        free(files[i]);
    }

    // Free the array of file information
    free(files);

    return EXIT_SUCCESS;
}