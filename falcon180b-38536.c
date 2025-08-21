//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/stat.h>

#define MAX_PATH 1024

typedef struct {
    char path[MAX_PATH];
    int is_file;
} file_t;

void backup_directory(const char* dir_path, const char* backup_dir) {
    DIR* dir = opendir(dir_path);
    if (dir == NULL) {
        printf("Error: could not open directory '%s'\n", dir_path);
        return;
    }

    char backup_path[MAX_PATH];
    sprintf(backup_path, "%s/%s", backup_dir, dir_path);
    mkdir(backup_path, 0777);

    struct dirent* ent;
    while ((ent = readdir(dir))!= NULL) {
        if (ent->d_name[0] == '.') {
            continue;
        }

        char file_path[MAX_PATH];
        sprintf(file_path, "%s/%s", dir_path, ent->d_name);

        struct stat st;
        stat(file_path, &st);

        if (S_ISDIR(st.st_mode)) {
            backup_directory(file_path, backup_dir);
        } else {
            backup_file(file_path, backup_dir);
        }
    }

    closedir(dir);
}

void backup_file(const char* file_path, const char* backup_dir) {
    char backup_path[MAX_PATH];
    sprintf(backup_path, "%s/%s", backup_dir, file_path);

    FILE* src_file = fopen(file_path, "rb");
    if (src_file == NULL) {
        printf("Error: could not open file '%s'\n", file_path);
        return;
    }

    FILE* dest_file = fopen(backup_path, "wb");
    if (dest_file == NULL) {
        printf("Error: could not create file '%s'\n", backup_path);
        fclose(src_file);
        return;
    }

    char buffer[4096];
    size_t bytes_read;

    while ((bytes_read = fread(buffer, 1, sizeof(buffer), src_file)) > 0) {
        fwrite(buffer, 1, bytes_read, dest_file);
    }

    fclose(src_file);
    fclose(dest_file);
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        printf("Usage: %s <source_directory> <backup_directory>\n", argv[0]);
        return 1;
    }

    char* src_dir = argv[1];
    char* backup_dir = argv[2];

    backup_directory(src_dir, backup_dir);

    return 0;
}