//Falcon-180B DATASET v1.0 Category: File Synchronizer ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_LINE_LENGTH 1024
#define MAX_PATH_LENGTH 1024

char *get_file_extension(char *filename) {
    int i;
    char *ext = NULL;
    for (i = strlen(filename) - 1; i >= 0 && filename[i]!= '.'; i--)
        ;
    if (i >= 0) {
        ext = (char *)malloc(i + 1);
        strncpy(ext, filename + i + 1, i + 1);
        ext[i] = '\0';
    }
    return ext;
}

int is_directory(char *path) {
    struct stat st;
    if (stat(path, &st) == 0) {
        return S_ISDIR(st.st_mode);
    }
    return 0;
}

void sync_files(char *source_dir, char *dest_dir) {
    DIR *src_dir = opendir(source_dir);
    if (!src_dir) {
        fprintf(stderr, "Error: cannot open source directory '%s'\n", source_dir);
        exit(1);
    }
    struct dirent *ent;
    while ((ent = readdir(src_dir))!= NULL) {
        char src_path[MAX_PATH_LENGTH];
        char dest_path[MAX_PATH_LENGTH];
        sprintf(src_path, "%s/%s", source_dir, ent->d_name);
        char *ext = get_file_extension(src_path);
        if (ext && strcmp(ext, ".txt") == 0) {
            sprintf(dest_path, "%s/%s", dest_dir, ent->d_name);
            if (is_directory(dest_path)) {
                sync_files(src_path, dest_path);
            } else {
                copy_file(src_path, dest_path);
            }
        }
        free(ext);
    }
    closedir(src_dir);
}

void copy_file(char *src_path, char *dest_path) {
    FILE *src_file = fopen(src_path, "r");
    if (!src_file) {
        fprintf(stderr, "Error: cannot open source file '%s'\n", src_path);
        exit(1);
    }
    FILE *dest_file = fopen(dest_path, "w");
    if (!dest_file) {
        fprintf(stderr, "Error: cannot open destination file '%s'\n", dest_path);
        exit(1);
    }
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, src_file)!= NULL) {
        fputs(line, dest_file);
    }
    fclose(src_file);
    fclose(dest_file);
}

int main(int argc, char **argv) {
    if (argc!= 3) {
        fprintf(stderr, "Usage: %s source_directory destination_directory\n", argv[0]);
        exit(1);
    }
    sync_files(argv[1], argv[2]);
    return 0;
}