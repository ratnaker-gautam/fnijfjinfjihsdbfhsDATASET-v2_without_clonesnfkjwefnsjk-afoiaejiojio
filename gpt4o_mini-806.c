//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define BLOCK_SIZE 512
#define MAX_FILES 100
#define MAX_FILENAME 256

typedef struct {
    char filename[MAX_FILENAME];
    size_t size;
    off_t offset;
} FileEntry;

typedef struct {
    FileEntry entries[MAX_FILES];
    int count;
} RecoveryList;

void init_recovery_list(RecoveryList *list) {
    list->count = 0;
}

void add_file_to_recovery_list(RecoveryList *list, const char *filename, size_t size, off_t offset) {
    if (list->count < MAX_FILES) {
        strncpy(list->entries[list->count].filename, filename, MAX_FILENAME);
        list->entries[list->count].size = size;
        list->entries[list->count].offset = offset;
        list->count++;
    } else {
        fprintf(stderr, "Recovery list is full, cannot add more files.\n");
    }
}

void print_recovery_list(const RecoveryList *list) {
    printf("Files available for recovery:\n");
    for (int i = 0; i < list->count; i++) {
        printf("%d: %s, Size: %zu bytes, Offset: %lld bytes\n",
            i + 1,
            list->entries[i].filename,
            list->entries[i].size,
            (long long)list->entries[i].offset);
    }
}

void recover_file(const char *source, const FileEntry *fileEntry) {
    int src_fd = open(source, O_RDONLY);
    if (src_fd < 0) {
        perror("Failed to open source file");
        return;
    }

    char *buffer = (char *)malloc(fileEntry->size);
    if (!buffer) {
        fprintf(stderr, "Failed to allocate buffer for file recovery.\n");
        close(src_fd);
        return;
    }

    if (lseek(src_fd, fileEntry->offset, SEEK_SET) == -1) {
        perror("Failed to seek in source file");
        free(buffer);
        close(src_fd);
        return;
    }

    ssize_t bytes_read = read(src_fd, buffer, fileEntry->size);
    if (bytes_read < 0) {
        perror("Failed to read from source file");
    } else if (bytes_read != fileEntry->size) {
        fprintf(stderr, "Read %zd bytes but expected %zu bytes\n", bytes_read, fileEntry->size);
    } else {
        int dest_fd = open(fileEntry->filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (dest_fd < 0) {
            perror("Failed to create destination file");
        } else {
            ssize_t bytes_written = write(dest_fd, buffer, fileEntry->size);
            if (bytes_written < 0) {
                perror("Failed to write to destination file");
            } else if (bytes_written != fileEntry->size) {
                fprintf(stderr, "Wrote %zd bytes but expected %zu bytes\n", bytes_written, fileEntry->size);
            } else {
                printf("Successfully recovered file: %s\n", fileEntry->filename);
            }
            close(dest_fd);
        }
    }

    free(buffer);
    close(src_fd);
}

void recover_files(const char *source, const RecoveryList *list) {
    for (int i = 0; i < list->count; i++) {
        recover_file(source, &list->entries[i]);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <source file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *source_file = argv[1];
    RecoveryList recovery_list;
    init_recovery_list(&recovery_list);

    // Populate recovery list (In reality, you would determine these dynamically)
    add_file_to_recovery_list(&recovery_list, "recovered_file1.txt", 1024, 0);
    add_file_to_recovery_list(&recovery_list, "recovered_file2.txt", 2048, 1024);
    
    print_recovery_list(&recovery_list);
    recover_files(source_file, &recovery_list);

    return EXIT_SUCCESS;
}