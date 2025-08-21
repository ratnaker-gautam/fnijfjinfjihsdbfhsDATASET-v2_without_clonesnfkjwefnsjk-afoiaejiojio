//Falcon-180B DATASET v1.0 Category: Disk space analyzer ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>

#define MAX_PATH 1024

typedef struct {
    char path[MAX_PATH];
    int size;
    int files;
    int dirs;
} dir_t;

void add_dir(const char *path, dir_t *dir) {
    DIR *d;
    struct dirent *ent;
    d = opendir(path);
    if (d) {
        while ((ent = readdir(d))!= NULL) {
            if (ent->d_type == DT_DIR) {
                dir_t child;
                strncpy(child.path, path, MAX_PATH);
                strncat(child.path, "/", MAX_PATH);
                strncat(child.path, ent->d_name, MAX_PATH);
                add_dir(child.path, &child);
                dir->dirs++;
                dir->size += child.size;
            } else {
                dir->files++;
                dir->size += ent->d_reclen;
            }
        }
        closedir(d);
    }
}

int main(int argc, char **argv) {
    int i;
    dir_t root;
    strcpy(root.path, "/");
    root.size = 0;
    root.files = 0;
    root.dirs = 0;
    add_dir("/", &root);
    printf("Total files: %d\n", root.files);
    printf("Total directories: %d\n", root.dirs);
    printf("Total size (bytes): %d\n", root.size);
    return 0;
}