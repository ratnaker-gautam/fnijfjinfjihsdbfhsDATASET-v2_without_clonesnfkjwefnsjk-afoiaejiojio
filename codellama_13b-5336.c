//Code Llama-13B DATASET v1.0 Category: File system simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct File {
    char* name;
    char* contents;
};

struct Directory {
    char* name;
    struct File** files;
    struct Directory** directories;
    int num_files;
    int num_directories;
};

struct FileSystem {
    struct Directory* root;
};

void init_file_system(struct FileSystem* fs) {
    fs->root = (struct Directory*)malloc(sizeof(struct Directory));
    fs->root->name = "/";
    fs->root->num_files = 0;
    fs->root->num_directories = 0;
    fs->root->files = NULL;
    fs->root->directories = NULL;
}

void add_file(struct FileSystem* fs, const char* path, const char* contents) {
    struct Directory* curr = fs->root;
    struct File* file = (struct File*)malloc(sizeof(struct File));
    file->name = (char*)malloc(strlen(path) + 1);
    strcpy(file->name, path);
    file->contents = (char*)malloc(strlen(contents) + 1);
    strcpy(file->contents, contents);

    char* dir_name = strtok(path, "/");
    while (dir_name != NULL) {
        struct Directory* dir = NULL;
        for (int i = 0; i < curr->num_directories; i++) {
            if (strcmp(curr->directories[i]->name, dir_name) == 0) {
                dir = curr->directories[i];
                break;
            }
        }
        if (dir == NULL) {
            dir = (struct Directory*)malloc(sizeof(struct Directory));
            dir->name = (char*)malloc(strlen(dir_name) + 1);
            strcpy(dir->name, dir_name);
            dir->num_files = 0;
            dir->num_directories = 0;
            dir->files = NULL;
            dir->directories = NULL;
            curr->directories[curr->num_directories++] = dir;
        }
        curr = dir;
        dir_name = strtok(NULL, "/");
    }
    curr->files[curr->num_files++] = file;
}

void print_file_system(struct FileSystem* fs) {
    print_directory(fs->root);
}

void print_directory(struct Directory* dir) {
    printf("%s\n", dir->name);
    for (int i = 0; i < dir->num_files; i++) {
        printf("\t%s\n", dir->files[i]->name);
    }
    for (int i = 0; i < dir->num_directories; i++) {
        print_directory(dir->directories[i]);
    }
}

int main() {
    struct FileSystem fs;
    init_file_system(&fs);
    add_file(&fs, "/foo/bar.txt", "Hello, world!");
    add_file(&fs, "/foo/baz.txt", "Hello, again!");
    add_file(&fs, "/qux/quux.txt", "Goodbye!");
    print_file_system(&fs);
    return 0;
}