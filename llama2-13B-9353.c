//LLAMA2-13B DATASET v1.0 Category: File system simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#define BLOCK_SIZE 512
#define MAX_FILES 1024

struct file {
    char *name;
    size_t size;
    off_t offset;
    char data[BLOCK_SIZE];
};

struct file_system {
    struct file **files;
    size_t num_files;
};

void file_system_init(struct file_system *fs) {
    fs->files = calloc(MAX_FILES, sizeof(struct file));
    fs->num_files = 0;
}

void file_system_add_file(struct file_system *fs, char *name, size_t size) {
    struct file *file = calloc(1, sizeof(struct file));
    file->name = name;
    file->size = size;
    file->offset = 0;
    fs->files[fs->num_files] = file;
    fs->num_files++;
}

void file_system_read(struct file_system *fs, char *name, char *buf, size_t size) {
    struct file *file = fs->files[fs->num_files];
    size_t remaining = file->size - file->offset;
    size_t bytes_read = remaining > size ? size : remaining;

    memcpy(buf, file->data + file->offset, bytes_read);
    file->offset += bytes_read;

    if (file->offset == file->size) {
        file->offset = 0;
    }
}

void file_system_write(struct file_system *fs, char *name, char *buf, size_t size) {
    struct file *file = fs->files[fs->num_files];
    size_t remaining = file->size - file->offset;
    size_t bytes_written = remaining > size ? size : remaining;

    memcpy(file->data + file->offset, buf, bytes_written);
    file->offset += bytes_written;

    if (file->offset == file->size) {
        file->offset = 0;
    }
}

void file_system_remove(struct file_system *fs, char *name) {
    int i;
    for (i = 0; i < fs->num_files; i++) {
        if (strcmp(fs->files[i]->name, name) == 0) {
            free(fs->files[i]);
            fs->files[i] = NULL;
            fs->num_files--;
            break;
        }
    }
}

int main() {
    struct file_system fs;

    file_system_init(&fs);

    file_system_add_file(&fs, "file1.txt", 1024);
    file_system_add_file(&fs, "file2.txt", 2048);

    char buf[1024];
    file_system_read(&fs, "file1.txt", buf, 1024);
    printf("File1 contents: %s\n", buf);

    char *ptr = buf;
    for (int i = 0; i < 10; i++) {
        file_system_write(&fs, "file1.txt", ptr, 128);
        ptr += 128;
    }

    file_system_read(&fs, "file1.txt", buf, 1024);
    printf("File1 contents after modification: %s\n", buf);

    file_system_remove(&fs, "file2.txt");

    return 0;
}