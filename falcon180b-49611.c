//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PATH 256

typedef struct {
    char name[MAX_PATH];
    int is_file;
    int size;
} file_t;

typedef struct {
    file_t files[100];
    int num_files;
} directory_t;

void create_file(directory_t *dir, const char *name, int is_file, int size) {
    if (dir->num_files >= 100) {
        printf("Directory is full.\n");
        return;
    }

    strcpy(dir->files[dir->num_files].name, name);
    dir->files[dir->num_files].is_file = is_file;
    dir->files[dir->num_files].size = size;

    dir->num_files++;
}

void delete_file(directory_t *dir, const char *name) {
    int i;

    for (i = 0; i < dir->num_files; i++) {
        if (strcmp(dir->files[i].name, name) == 0) {
            dir->num_files--;

            if (i < dir->num_files) {
                memmove(&dir->files[i], &dir->files[i+1], sizeof(file_t) * (dir->num_files - i));
            }

            break;
        }
    }
}

void list_files(directory_t *dir) {
    int i;

    printf("Directory listing:\n");

    for (i = 0; i < dir->num_files; i++) {
        printf("%s (%d bytes)\n", dir->files[i].name, dir->files[i].size);
    }
}

int main() {
    directory_t root_dir;
    memset(&root_dir, 0, sizeof(root_dir));

    create_file(&root_dir, "file1.txt", 1, 42);
    create_file(&root_dir, "file2.txt", 1, 1337);
    create_file(&root_dir, "subdir", 0, 0);

    list_files(&root_dir);

    delete_file(&root_dir, "file1.txt");

    list_files(&root_dir);

    return 0;
}