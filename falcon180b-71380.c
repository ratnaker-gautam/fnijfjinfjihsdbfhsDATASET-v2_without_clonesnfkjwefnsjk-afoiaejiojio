//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>

#define MAX_PATH 1024
#define BACKUP_DIR "backup"

typedef struct {
    char path[MAX_PATH];
    time_t mtime;
} FileInfo;

void create_backup_dir(void) {
    char backup_path[MAX_PATH];
    strcpy(backup_path, BACKUP_DIR);
    mkdir(backup_path, 0777);
}

void backup_file(const char* path) {
    char backup_path[MAX_PATH];
    strcpy(backup_path, BACKUP_DIR);
    strcat(backup_path, "/");
    strcat(backup_path, path);

    FILE* backup_file = fopen(backup_path, "wb");
    if (backup_file == NULL) {
        printf("Error: Failed to create backup file.\n");
        return;
    }

    FILE* input_file = fopen(path, "rb");
    if (input_file == NULL) {
        printf("Error: Failed to open input file.\n");
        fclose(backup_file);
        remove(backup_path);
        return;
    }

    char buffer[4096];
    size_t bytes_read;

    while ((bytes_read = fread(buffer, 1, sizeof(buffer), input_file)) > 0) {
        fwrite(buffer, 1, bytes_read, backup_file);
    }

    fclose(input_file);
    fclose(backup_file);
}

void backup_directory(const char* path) {
    DIR* dir = opendir(path);
    if (dir == NULL) {
        printf("Error: Failed to open directory.\n");
        return;
    }

    struct dirent* entry;
    while ((entry = readdir(dir))!= NULL) {
        char full_path[MAX_PATH];
        strcpy(full_path, path);
        strcat(full_path, "/");
        strcat(full_path, entry->d_name);

        struct stat st;
        stat(full_path, &st);

        if (S_ISDIR(st.st_mode)) {
            backup_directory(full_path);
        } else {
            backup_file(full_path);
        }
    }

    closedir(dir);
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <directory>\n", argv[0]);
        return 1;
    }

    create_backup_dir();

    backup_directory(argv[1]);

    return 0;
}