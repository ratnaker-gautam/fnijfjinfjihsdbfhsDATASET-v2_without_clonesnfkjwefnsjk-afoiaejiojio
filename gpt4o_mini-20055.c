//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct File {
    char name[50];
    int size; // size in KB
} File;

typedef struct Directory {
    char name[50];
    struct Directory *subDirs[10];
    File *files[10];
    int subDirCount;
    int fileCount;
} Directory;

Directory *create_directory(const char *name) {
    Directory *d = (Directory *)malloc(sizeof(Directory));
    strcpy(d->name, name);
    d->subDirCount = 0;
    d->fileCount = 0;
    return d;
}

File *create_file(const char *name, int size) {
    File *f = (File *)malloc(sizeof(File));
    strcpy(f->name, name);
    f->size = size;
    return f;
}

void add_file(Directory *d, const char *name, int size) {
    if (d->fileCount < 10) {
        d->files[d->fileCount++] = create_file(name, size);
    } else {
        printf("Directory %s is full, can't add more files.\n", d->name);
    }
}

void add_directory(Directory *parent, const char *name) {
    if (parent->subDirCount < 10) {
        parent->subDirs[parent->subDirCount++] = create_directory(name);
    } else {
        printf("Directory %s is full, can't add more directories.\n", parent->name);
    }
}

void list_files(Directory *d) {
    printf("Files in directory %s:\n", d->name);
    for (int i = 0; i < d->fileCount; ++i) {
        printf("  - %s (%d KB)\n", d->files[i]->name, d->files[i]->size);
    }
    for (int i = 0; i < d->subDirCount; ++i) {
        printf("  - [Directory] %s\n", d->subDirs[i]->name);
    }
}

void delete_file(Directory *d, const char *name) {
    for (int i = 0; i < d->fileCount; ++i) {
        if (strcmp(d->files[i]->name, name) == 0) {
            free(d->files[i]);
            d->files[i] = d->files[--d->fileCount];
            printf("File %s deleted from %s.\n", name, d->name);
            return;
        }
    }
    printf("File %s not found in directory %s.\n", name, d->name);
}

void free_directory(Directory *d) {
    for (int i = 0; i < d->fileCount; ++i) {
        free(d->files[i]);
    }
    for (int i = 0; i < d->subDirCount; ++i) {
        free_directory(d->subDirs[i]);
    }
    free(d);
}

int main() {
    Directory *root = create_directory("root");
    add_file(root, "file1.txt", 50);
    add_file(root, "file2.doc", 100);
    add_directory(root, "subdir1");
    add_directory(root, "subdir2");
    
    list_files(root);
    
    delete_file(root, "file1.txt");
    list_files(root);
    
    Directory *subdir1 = root->subDirs[0];
    add_file(subdir1, "file3.pdf", 200);
    add_file(subdir1, "file4.txt", 25);
    list_files(subdir1);
    
    delete_file(subdir1, "file3.pdf");
    list_files(subdir1);
    
    free_directory(root);
    return 0;
}