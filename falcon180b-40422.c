//Falcon-180B DATASET v1.0 Category: File Synchronizer ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

typedef struct {
    char src_path[1024];
    char dest_path[1024];
} FilePair;

void sync_files(char* src_dir, char* dest_dir) {
    DIR* dir = opendir(src_dir);
    if (dir == NULL) {
        printf("Error opening source directory: %s\n", src_dir);
        exit(1);
    }

    FilePair file_pair;
    memset(&file_pair, 0, sizeof(file_pair));

    struct dirent* ent;
    while ((ent = readdir(dir))!= NULL) {
        if (ent->d_type == DT_REG) { // Regular file
            strcpy(file_pair.src_path, src_dir);
            strcat(file_pair.src_path, "/");
            strcat(file_pair.src_path, ent->d_name);

            strcpy(file_pair.dest_path, dest_dir);
            strcat(file_pair.dest_path, "/");
            strcat(file_pair.dest_path, ent->d_name);

            sync_file(file_pair.src_path, file_pair.dest_path);
        }
    }

    closedir(dir);
}

void sync_file(char* src_path, char* dest_path) {
    FILE* src_file = fopen(src_path, "rb");
    if (src_file == NULL) {
        printf("Error opening source file: %s\n", src_path);
        exit(1);
    }

    FILE* dest_file = fopen(dest_path, "wb");
    if (dest_file == NULL) {
        printf("Error creating destination file: %s\n", dest_path);
        exit(1);
    }

    char buffer[BUFFER_SIZE];
    int bytes_read = 0;
    while ((bytes_read = fread(buffer, 1, BUFFER_SIZE, src_file)) > 0) {
        fwrite(buffer, 1, bytes_read, dest_file);
    }

    fclose(src_file);
    fclose(dest_file);
}

int main(int argc, char** argv) {
    if (argc!= 4) {
        printf("Usage: %s <source_directory> <destination_directory> <file_extension>\n", argv[0]);
        exit(1);
    }

    char* src_dir = argv[1];
    char* dest_dir = argv[2];
    char* ext = argv[3];

    char src_path[1024];
    char dest_path[1024];

    sprintf(src_path, "%s/*.%s", src_dir, ext);
    src_path[strlen(src_path) - strlen(ext)] = '\0';

    sprintf(dest_path, "%s", dest_dir);

    sync_files(src_path, dest_path);

    return 0;
}