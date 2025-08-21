//Falcon-180B DATASET v1.0 Category: File Synchronizer ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <dirent.h>

#define MAX_PATH 1024
#define BUFFER_SIZE 1024

typedef struct {
    char source_path[MAX_PATH];
    char dest_path[MAX_PATH];
} file_t;

void sync_files(file_t *files, int num_files) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].source_path, files[i].dest_path)!= 0) {
            copy_file(files[i].source_path, files[i].dest_path);
        }
    }
}

void copy_file(char *source_path, char *dest_path) {
    FILE *src_file, *dest_file;
    char buffer[BUFFER_SIZE];
    int bytes_read, bytes_written;

    src_file = fopen(source_path, "rb");
    if (src_file == NULL) {
        printf("Error opening source file: %s\n", source_path);
        exit(1);
    }

    dest_file = fopen(dest_path, "wb");
    if (dest_file == NULL) {
        printf("Error opening destination file: %s\n", dest_path);
        exit(1);
    }

    while ((bytes_read = fread(buffer, sizeof(char), BUFFER_SIZE, src_file)) > 0) {
        bytes_written = fwrite(buffer, sizeof(char), bytes_read, dest_file);
        if (bytes_written!= bytes_read) {
            printf("Error writing to destination file: %s\n", dest_path);
            exit(1);
        }
    }

    fclose(src_file);
    fclose(dest_file);
}

void get_files(char *source_path, file_t *files, int *num_files) {
    DIR *dir;
    struct dirent *ent;
    dir = opendir(source_path);
    if (dir!= NULL) {
        *num_files = 0;
        while ((ent = readdir(dir))!= NULL) {
            if (ent->d_type == DT_REG) {
                strcpy(files[*num_files].source_path, source_path);
                strcat(files[*num_files].source_path, "/");
                strcat(files[*num_files].source_path, ent->d_name);
                strcpy(files[*num_files].dest_path, ent->d_name);
                (*num_files)++;
            }
        }
        closedir(dir);
    }
}

int main(int argc, char **argv) {
    if (argc!= 3) {
        printf("Usage: %s <source_path> <destination_path>\n", argv[0]);
        exit(1);
    }

    char source_path[MAX_PATH] = {0}, dest_path[MAX_PATH] = {0};
    strcpy(source_path, argv[1]);
    strcpy(dest_path, argv[2]);

    int num_files = 0;
    file_t files[100];

    get_files(source_path, files, &num_files);
    sync_files(files, num_files);

    return 0;
}