//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_FILE_NAME_LENGTH 256
#define MAX_FILES_TO_BACKUP 100
#define MAX_BACKUP_DIRECTORY_LENGTH 256

typedef struct {
    char file_name[MAX_FILE_NAME_LENGTH];
    bool is_backup_needed;
} File;

typedef struct {
    char backup_directory[MAX_BACKUP_DIRECTORY_LENGTH];
    File files_to_backup[MAX_FILES_TO_BACKUP];
    int num_files_to_backup;
} Backup;

void init_backup(Backup* backup) {
    strcpy(backup->backup_directory, "backup");
    backup->num_files_to_backup = 0;
}

void add_file_to_backup(Backup* backup, const char* file_name) {
    File* file = &backup->files_to_backup[backup->num_files_to_backup];
    strcpy(file->file_name, file_name);
    file->is_backup_needed = true;
    backup->num_files_to_backup++;
}

void backup_files(Backup* backup) {
    for (int i = 0; i < backup->num_files_to_backup; i++) {
        File* file = &backup->files_to_backup[i];
        if (file->is_backup_needed) {
            char backup_file_path[MAX_FILE_NAME_LENGTH + MAX_BACKUP_DIRECTORY_LENGTH];
            strcpy(backup_file_path, backup->backup_directory);
            strcat(backup_file_path, "/");
            strcat(backup_file_path, file->file_name);
            FILE* backup_file = fopen(backup_file_path, "w");
            if (backup_file == NULL) {
                printf("Error: failed to create backup file %s\n", backup_file_path);
            } else {
                printf("Backed up file %s\n", backup_file_path);
            }
            fclose(backup_file);
            file->is_backup_needed = false;
        }
    }
}

int main() {
    Backup backup;
    init_backup(&backup);

    add_file_to_backup(&backup, "file1.txt");
    add_file_to_backup(&backup, "file2.txt");
    add_file_to_backup(&backup, "file3.txt");

    backup_files(&backup);

    return 0;
}