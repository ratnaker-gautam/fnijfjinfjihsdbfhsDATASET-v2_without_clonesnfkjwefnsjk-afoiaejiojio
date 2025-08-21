//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILE_NAME_LENGTH 256
#define MAX_BACKUP_FILES 10
#define MAX_BACKUP_DIR_LENGTH 256

typedef struct {
    time_t time;
    char file_name[MAX_FILE_NAME_LENGTH];
} BackupFile;

typedef struct {
    BackupFile files[MAX_BACKUP_FILES];
    int num_files;
    char backup_dir[MAX_BACKUP_DIR_LENGTH];
} BackupSystem;

void init_backup_system(BackupSystem* system, const char* backup_dir) {
    system->num_files = 0;
    strcpy(system->backup_dir, backup_dir);
}

int add_file_to_backup(BackupSystem* system, const char* file_name) {
    if (system->num_files >= MAX_BACKUP_FILES) {
        printf("Error: Backup system is full.\n");
        return -1;
    }

    BackupFile* new_file = &system->files[system->num_files];
    strcpy(new_file->file_name, file_name);
    time(&new_file->time);

    system->num_files++;
    return 0;
}

int backup_files(BackupSystem* system) {
    char backup_file_path[MAX_BACKUP_DIR_LENGTH + 20];
    sprintf(backup_file_path, "%s/backup_%ld.txt", system->backup_dir, time(NULL));

    FILE* backup_file = fopen(backup_file_path, "w");
    if (backup_file == NULL) {
        printf("Error: Could not create backup file.\n");
        return -1;
    }

    for (int i = 0; i < system->num_files; i++) {
        BackupFile* file = &system->files[i];
        fprintf(backup_file, "%s - %ld\n", file->file_name, file->time);
    }

    fclose(backup_file);
    printf("Backup complete.\n");
    return 0;
}

int main() {
    BackupSystem backup_system;
    init_backup_system(&backup_system, "backup_dir");

    add_file_to_backup(&backup_system, "file1.txt");
    add_file_to_backup(&backup_system, "file2.txt");
    add_file_to_backup(&backup_system, "file3.txt");

    backup_files(&backup_system);

    return 0;
}