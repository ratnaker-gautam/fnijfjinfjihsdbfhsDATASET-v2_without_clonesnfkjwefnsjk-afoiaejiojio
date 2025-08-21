//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LEN 255
#define MAX_FILE_SIZE 1024 * 1024 * 10 // 10 MB

typedef struct file_info {
    char filename[MAX_FILE_NAME_LEN];
    size_t file_size;
    time_t creation_time;
    time_t backup_time;
} file_info_t;

void backup_file(file_info_t *file_info) {
    char backup_filename[MAX_FILE_NAME_LEN];
    strcpy(backup_filename, file_info->filename);
    strcat(backup_filename, ".bak");

    FILE *backup_file = fopen(backup_filename, "wb");
    if (backup_file == NULL) {
        printf("Error: could not create backup file %s\n", backup_filename);
        return;
    }

    FILE *original_file = fopen(file_info->filename, "rb");
    if (original_file == NULL) {
        printf("Error: could not open original file %s\n", file_info->filename);
        fclose(backup_file);
        return;
    }

    char buffer[MAX_FILE_SIZE];
    size_t bytes_read;

    while ((bytes_read = fread(buffer, 1, MAX_FILE_SIZE, original_file)) > 0) {
        fwrite(buffer, 1, bytes_read, backup_file);
    }

    fclose(original_file);
    fclose(backup_file);

    file_info->backup_time = time(NULL);
}

int main() {
    file_info_t file_info;
    strcpy(file_info.filename, "example.txt");
    file_info.file_size = 1024;
    file_info.creation_time = 0;
    file_info.backup_time = 0;

    while (1) {
        time_t current_time = time(NULL);

        if (file_info.creation_time == 0 && file_info.backup_time == 0) {
            // First run, create the original file
            FILE *original_file = fopen(file_info.filename, "wb");
            if (original_file == NULL) {
                printf("Error: could not create original file %s\n", file_info.filename);
                exit(1);
            }
            fprintf(original_file, "Hello, world!\n");
            fclose(original_file);
            file_info.creation_time = current_time;
        } else if (current_time - file_info.backup_time >= 3600) {
            // Time to backup the file
            backup_file(&file_info);
        }

        sleep(1);
    }

    return 0;
}