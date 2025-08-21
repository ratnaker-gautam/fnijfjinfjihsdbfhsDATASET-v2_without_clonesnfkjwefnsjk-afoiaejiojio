//Falcon-180B DATASET v1.0 Category: File Synchronizer ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/stat.h>
#include <dirent.h>
#include <sys/types.h>

#define MAX_PATH 256

typedef struct {
    char path[MAX_PATH];
    time_t mtime;
    int is_file;
} FileEntry;

int compare_file_entries(const void *a, const void *b) {
    const FileEntry *entry_a = (const FileEntry *)a;
    const FileEntry *entry_b = (const FileEntry *)b;

    if (entry_a->is_file &&!entry_b->is_file) {
        return -1;
    } else if (!entry_a->is_file && entry_b->is_file) {
        return 1;
    } else {
        return strcmp(entry_a->path, entry_b->path);
    }
}

void add_file_entry(FileEntry *entries, int *count, const char *path) {
    struct stat file_stat;
    if (stat(path, &file_stat) == -1) {
        fprintf(stderr, "Error: Failed to stat '%s'\n", path);
        exit(1);
    }

    FileEntry new_entry;
    strncpy(new_entry.path, path, MAX_PATH - 1);
    new_entry.path[MAX_PATH - 1] = '\0';
    new_entry.mtime = file_stat.st_mtime;
    new_entry.is_file = S_ISREG(file_stat.st_mode);

    qsort(entries, *count, sizeof(FileEntry), compare_file_entries);

    (*count)++;
}

void print_file_entries(FileEntry *entries, int count) {
    for (int i = 0; i < count; i++) {
        printf("%s\n", entries[i].path);
    }
}

int main() {
    int count = 0;
    FileEntry entries[MAX_PATH];

    add_file_entry(entries, &count, "/path/to/file1.txt");
    add_file_entry(entries, &count, "/path/to/file2.txt");
    add_file_entry(entries, &count, "/path/to/subdir/");

    print_file_entries(entries, count);

    return 0;
}