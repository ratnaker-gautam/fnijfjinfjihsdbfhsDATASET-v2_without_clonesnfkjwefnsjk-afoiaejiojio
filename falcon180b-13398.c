//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

#define MAX_PATH 1024 // Maximum file path length

typedef struct {
    char name[MAX_PATH];
    int is_file;
    int size;
} File;

typedef struct {
    File files[MAX_PATH];
    int num_files;
} Directory;

void init_directory(Directory *dir) {
    dir->num_files = 0;
}

int add_file(Directory *dir, char *name, int is_file, int size) {
    if (dir->num_files >= MAX_PATH) {
        return -1;
    }
    strcpy(dir->files[dir->num_files].name, name);
    dir->files[dir->num_files].is_file = is_file;
    dir->files[dir->num_files].size = size;
    dir->num_files++;
    return 0;
}

void print_directory(Directory *dir) {
    printf("Directory:\n");
    for (int i = 0; i < dir->num_files; i++) {
        printf("%s (%d bytes)\n", dir->files[i].name, dir->files[i].size);
    }
}

int main() {
    Directory root;
    init_directory(&root);
    add_file(&root, "file1.txt", 1, 10);
    add_file(&root, "dir1", 0, 0);
    add_file(&root, "file2.txt", 1, 20);
    add_file(&root, "dir2", 0, 0);
    add_file(&root, "file3.txt", 1, 30);
    add_file(&root, "dir3", 0, 0);
    print_directory(&root);
    return 0;
}