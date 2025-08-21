//Falcon-180B DATASET v1.0 Category: Disk space analyzer ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/stat.h>
#include <string.h>

#define BUF_SIZE 1024 // buffer size for file names
#define MAX_DIR_DEPTH 100 // maximum directory depth

typedef struct {
    char *name;
    long size;
    struct dirent *dir;
} File;

void get_files(char *dir, int depth, File **files, int *num_files) {
    DIR *d;
    struct dirent *dir_ent;
    d = opendir(dir);
    if (d) {
        while ((dir_ent = readdir(d))!= NULL) {
            if (depth < MAX_DIR_DEPTH) {
                if (dir_ent->d_type == DT_DIR) {
                    char *sub_dir = malloc(strlen(dir) + strlen(dir_ent->d_name) + 2);
                    strcpy(sub_dir, dir);
                    strcat(sub_dir, "/");
                    strcat(sub_dir, dir_ent->d_name);
                    get_files(sub_dir, depth + 1, files, num_files);
                }
                else {
                    File *file = malloc(sizeof(File));
                    file->name = strdup(dir_ent->d_name);
                    file->size = dir_ent->d_reclen;
                    file->dir = dir_ent;
                    *num_files += 1;
                    realloc(*files, (*num_files) * sizeof(File));
                    (*files)[*num_files - 1] = *file;
                }
            }
        }
        closedir(d);
    }
}

void print_files(File *files, int num_files) {
    for (int i = 0; i < num_files; i++) {
        printf("%s (%ld bytes)\n", files[i].name, files[i].size);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <directory>\n", argv[0]);
        return 1;
    }
    char *dir = argv[1];
    File *files = NULL;
    int num_files = 0;
    get_files(dir, 0, &files, &num_files);
    print_files(files, num_files);
    for (int i = 0; i < num_files; i++) {
        free(files[i].name);
        free(files[i].dir);
    }
    free(files);
    return 0;
}