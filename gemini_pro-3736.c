//GEMINI-pro DATASET v1.0 Category: Disk space analyzer ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <errno.h>
#include <sys/stat.h>
#include <dirent.h>

#define TRUE  1
#define FALSE 0

// File size in bytes
typedef int64_t filesize_t;

// File analyzer state
typedef struct {
    size_t file_count;       // Number of files
    size_t directory_count;  // Number of directories
    filesize_t total_size;   // Total size of all files in bytes
} file_analyzer_state_t;

// Initialize file analyzer state
void file_analyzer_init(file_analyzer_state_t *state) {
    state->file_count = 0;
    state->directory_count = 0;
    state->total_size = 0;
}

// Recursively analyze a file or directory
int file_analyzer_analyze(const char *path, file_analyzer_state_t *state) {
    struct stat statbuf;
    if (stat(path, &statbuf) != 0) {
        fprintf(stderr, "Error: stat(%s) failed: %s\n", path, strerror(errno));
        return FALSE;
    }

    if (S_ISREG(statbuf.st_mode)) {
        // Regular file
        state->file_count++;
        state->total_size += statbuf.st_size;
    } else if (S_ISDIR(statbuf.st_mode)) {
        // Directory
        state->directory_count++;

        // Recursively analyze the directory
        DIR *dir = opendir(path);
        if (dir == NULL) {
            fprintf(stderr, "Error: opendir(%s) failed: %s\n", path, strerror(errno));
            return FALSE;
        }

        struct dirent *entry;
        while ((entry = readdir(dir)) != NULL) {
            if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
                // Skip current and parent directories
                continue;
            }

            char subpath[strlen(path) + strlen(entry->d_name) + 2];
            snprintf(subpath, sizeof(subpath), "%s/%s", path, entry->d_name);

            int ret = file_analyzer_analyze(subpath, state);
            if (ret == FALSE) {
                closedir(dir);
                return FALSE;
            }
        }

        closedir(dir);
    } else {
        // Other file type
        fprintf(stderr, "Error: Unknown file type for %s\n", path);
        return FALSE;
    }

    return TRUE;
}

// Print file analyzer state
void file_analyzer_print(const file_analyzer_state_t *state) {
    printf("File count: %zu\n", state->file_count);
    printf("Directory count: %zu\n", state->directory_count);
    printf("Total size: %zu bytes\n", state->total_size);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <path>\n", argv[0]);
        return EXIT_FAILURE;
    }

    file_analyzer_state_t state;
    file_analyzer_init(&state);

    int ret = file_analyzer_analyze(argv[1], &state);
    if (ret == FALSE) {
        return EXIT_FAILURE;
    }

    file_analyzer_print(&state);

    return EXIT_SUCCESS;
}