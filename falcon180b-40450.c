//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILE_NAME_LENGTH 100
#define MAX_BACKUP_FILES 10

typedef struct {
    char file_name[MAX_FILE_NAME_LENGTH];
    time_t last_modified;
    char backup_file_name[MAX_FILE_NAME_LENGTH];
} BackupFile;

BackupFile backup_files[MAX_BACKUP_FILES];
int num_backup_files = 0;

void backup_file(char* file_name) {
    BackupFile* backup_file = &backup_files[num_backup_files];
    strcpy(backup_file->file_name, file_name);
    backup_file->last_modified = time(NULL);
    strcat(backup_file->backup_file_name, "_backup_");
    strcat(backup_file->backup_file_name, file_name);
    strcat(backup_file->backup_file_name, ".bak");
    num_backup_files++;
}

void restore_file(char* file_name) {
    for (int i = 0; i < num_backup_files; i++) {
        BackupFile* backup_file = &backup_files[i];
        if (strcmp(backup_file->file_name, file_name) == 0) {
            remove(file_name);
            rename(backup_file->backup_file_name, file_name);
            break;
        }
    }
}

void print_backup_files() {
    printf("Backup Files:\n");
    for (int i = 0; i < num_backup_files; i++) {
        BackupFile* backup_file = &backup_files[i];
        printf("%s -> %s\n", backup_file->file_name, backup_file->backup_file_name);
    }
}

int main() {
    backup_file("file1.txt");
    backup_file("file2.txt");
    backup_file("file3.txt");

    print_backup_files();

    restore_file("file1.txt");

    print_backup_files();

    return 0;
}