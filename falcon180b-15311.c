//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE 1024 // Maximum size of a file
#define MAX_FILE_NAME_LEN 64 // Maximum length of a file name

// Directory structure
struct directory {
    char name[MAX_FILE_NAME_LEN];
    int num_files;
    struct file *files[MAX_FILE_SIZE];
};

// File structure
struct file {
    char name[MAX_FILE_NAME_LEN];
    int size;
    char data[MAX_FILE_SIZE];
};

void create_file(struct directory *dir, char *filename, int size) {
    struct file *file = malloc(sizeof(struct file));
    strcpy(file->name, filename);
    file->size = size;
    dir->num_files++;
    dir->files[dir->num_files - 1] = file;
}

void delete_file(struct directory *dir, char *filename) {
    int i;
    for (i = 0; i < dir->num_files; i++) {
        if (strcmp(dir->files[i]->name, filename) == 0) {
            free(dir->files[i]);
            dir->num_files--;
            dir->files[i] = dir->files[dir->num_files];
            break;
        }
    }
}

void rename_file(struct directory *dir, char *oldfilename, char *newfilename) {
    int i;
    for (i = 0; i < dir->num_files; i++) {
        if (strcmp(dir->files[i]->name, oldfilename) == 0) {
            strcpy(dir->files[i]->name, newfilename);
            break;
        }
    }
}

void display_files(struct directory *dir) {
    int i;
    for (i = 0; i < dir->num_files; i++) {
        printf("%s (%d bytes)\n", dir->files[i]->name, dir->files[i]->size);
    }
}

int main() {
    struct directory root_dir;
    strcpy(root_dir.name, "root");
    root_dir.num_files = 0;
    create_file(&root_dir, "file1.txt", 10);
    create_file(&root_dir, "file2.txt", 20);
    create_file(&root_dir, "file3.txt", 30);
    display_files(&root_dir);
    rename_file(&root_dir, "file1.txt", "file4.txt");
    display_files(&root_dir);
    delete_file(&root_dir, "file2.txt");
    display_files(&root_dir);
    return 0;
}