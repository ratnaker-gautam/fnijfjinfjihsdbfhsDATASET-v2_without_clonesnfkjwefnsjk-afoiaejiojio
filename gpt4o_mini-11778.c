//GPT-4o-mini DATASET v1.0 Category: Disk space analyzer ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <dirent.h>

#define MAX_PATH 1024
#define MAX_ENTRIES 1024

typedef struct {
    char name[MAX_PATH];
    long size;
} FileEntry;

void analyzeDiskSpace(const char *path, FileEntry entries[], int *count) {
    struct stat statbuf;
    DIR *dir;
    struct dirent *entry;

    dir = opendir(path);
    if (dir == NULL) {
        perror("Unable to read directory");
        return;
    }

    while ((entry = readdir(dir)) != NULL) {
        // Skip the "." and ".." entries
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        char fullPath[MAX_PATH];
        snprintf(fullPath, sizeof(fullPath), "%s/%s", path, entry->d_name);

        if (stat(fullPath, &statbuf) == -1) {
            perror("Unable to get file status");
            continue;
        }

        if (S_ISDIR(statbuf.st_mode)) {
            // Recursively analyze subdirectories
            analyzeDiskSpace(fullPath, entries, count);
        } else if (S_ISREG(statbuf.st_mode)) {
            strcpy(entries[*count].name, fullPath);
            entries[*count].size = statbuf.st_size;
            (*count)++;
        }
        
        if (*count >= MAX_ENTRIES) {
            fprintf(stderr, "Maximum number of entries reached. Stopping.\n");
            break;
        }
    }

    closedir(dir);
}

void sortEntries(FileEntry entries[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (entries[i].size < entries[j].size) {
                FileEntry temp = entries[i];
                entries[i] = entries[j];
                entries[j] = temp;
            }
        }
    }
}

void printEntries(const FileEntry entries[], int count) {
    printf("%-60s %10s\n", "File/Directory", "Size (Bytes)");
    printf("------------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-60s %10ld\n", entries[i].name, entries[i].size);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <directory>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    FileEntry entries[MAX_ENTRIES];
    int count = 0;

    analyzeDiskSpace(argv[1], entries, &count);
    sortEntries(entries, count);
    printEntries(entries, count);

    return 0;
}