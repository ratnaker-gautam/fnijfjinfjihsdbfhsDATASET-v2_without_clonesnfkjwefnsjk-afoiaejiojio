//GPT-4o-mini DATASET v1.0 Category: Disk space analyzer ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>

#define MAX_PATH 1024
#define FILE_TYPE_COUNT 10

typedef struct {
    char *ext;
    long total_size;
} FileTypeSize;

void initializeFileTypeSizes(FileTypeSize *types) {
    types[0].ext = strdup(".txt");
    types[0].total_size = 0;
    types[1].ext = strdup(".jpg");
    types[1].total_size = 0;
    types[2].ext = strdup(".png");
    types[2].total_size = 0;
    types[3].ext = strdup(".pdf");
    types[3].total_size = 0;
    types[4].ext = strdup(".doc");
    types[4].total_size = 0;
    types[5].ext = strdup(".mp3");
    types[5].total_size = 0;
    types[6].ext = strdup(".mp4");
    types[6].total_size = 0;
    types[7].ext = strdup(".zip");
    types[7].total_size = 0;
    types[8].ext = strdup(".exe");
    types[8].total_size = 0;
    types[9].ext = strdup(".other");
    types[9].total_size = 0;
}

void freeFileTypeSizes(FileTypeSize *types) {
    for (int i = 0; i < FILE_TYPE_COUNT; i++) {
        free(types[i].ext);
    }
}

void analyzeDirectory(const char *path, FileTypeSize *types, long *total_size) {
    struct dirent *entry;
    struct stat file_info;
    DIR *dir = opendir(path);

    if (!dir) {
        fprintf(stderr, "Error: could not open directory %s\n", path);
        return;
    }

    while ((entry = readdir(dir)) != NULL) {
        char full_path[MAX_PATH];
        snprintf(full_path, sizeof(full_path), "%s/%s", path, entry->d_name);

        // Skip the "." and ".." entries.
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        if (stat(full_path, &file_info) == -1) {
            fprintf(stderr, "Error: could not get stats for %s\n", full_path);
            continue;
        }

        if (S_ISDIR(file_info.st_mode)) {
            // Recursively analyze the directory.
            analyzeDirectory(full_path, types, total_size);
        } else {
            // Count size and file types
            *total_size += file_info.st_size;
            const char *ext = strrchr(entry->d_name, '.');

            if (ext) {
                int found = 0;
                for (int i = 0; i < FILE_TYPE_COUNT; i++) {
                    if (strcmp(ext, types[i].ext) == 0) {
                        types[i].total_size += file_info.st_size;
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    types[9].total_size += file_info.st_size; // "other" category
                }
            } else {
                types[9].total_size += file_info.st_size; // "other" category
            }
        }
    }
    closedir(dir);
}

void printAnalysisResults(const FileTypeSize *types, long total_size) {
    printf("\n===== Disk Space Analysis =====\n");
    printf("Total Size Used: %ld bytes\n", total_size);
    printf("File Type Sizes:\n");

    for (int i = 0; i < FILE_TYPE_COUNT; i++) {
        if (types[i].total_size > 0) {
            printf(" - %s files: %ld bytes\n", types[i].ext, types[i].total_size);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <directory_path>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *directory = argv[1];
    long total_size = 0;

    FileTypeSize types[FILE_TYPE_COUNT];
    initializeFileTypeSizes(types);

    analyzeDirectory(directory, types, &total_size);
    printAnalysisResults(types, total_size);
    freeFileTypeSizes(types);

    return EXIT_SUCCESS;
}