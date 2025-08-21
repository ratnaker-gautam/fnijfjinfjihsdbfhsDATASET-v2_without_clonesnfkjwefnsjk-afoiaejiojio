//Falcon2-11B DATASET v1.0 Category: File Backup System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
    // Initialize the backup process
    if (argc!= 4) {
        fprintf(stderr, "Usage: %s <source_dir> <dest_dir> <log_file>\n", argv[0]);
        return 1;
    }

    char *src_dir = argv[1];
    char *dest_dir = argv[2];
    char *log_file = argv[3];

    // Start the backup process
    char backup_dir[256];
    strcpy(backup_dir, dest_dir);
    strcat(backup_dir, "/backup");

    mkdir(backup_dir, 0777);

    backup(src_dir, backup_dir, log_file);

    return 0;
}

void backup(char *src_dir, char *dest_dir, char *log_file) {
    // Open the log file
    FILE *log = fopen(log_file, "w");
    if (log == NULL) {
        fprintf(stderr, "Error opening log file: %s\n", log_file);
        return;
    }

    // Copy files from src_dir to dest_dir
    char file_path[256];
    char dest_file_path[256];
    char *ptr = NULL;

    for (ptr = strtok(src_dir, "/"); ptr!= NULL; ptr = strtok(NULL, "/")) {
        strcpy(file_path, ptr);
        strcpy(dest_file_path, dest_dir);
        strcat(dest_file_path, "/");
        strcat(dest_file_path, ptr);

        FILE *src_file = fopen(file_path, "rb");
        if (src_file == NULL) {
            fprintf(log, "Error opening source file: %s\n", file_path);
            continue;
        }

        FILE *dest_file = fopen(dest_file_path, "wb");
        if (dest_file == NULL) {
            fprintf(log, "Error opening destination file: %s\n", dest_file_path);
            fclose(src_file);
            continue;
        }

        fclose(src_file);
        fclose(dest_file);
    }

    fclose(log);
}