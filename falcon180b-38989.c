//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LENGTH 100
#define MAX_BACKUP_FILES 10

typedef struct {
    char file_name[MAX_FILE_NAME_LENGTH];
    char backup_file_name[MAX_FILE_NAME_LENGTH];
    time_t backup_time;
} BackupFile;

void backup_file(char* file_name, char* backup_file_name) {
    FILE* file = fopen(file_name, "rb");
    FILE* backup_file = fopen(backup_file_name, "wb");

    if (file == NULL || backup_file == NULL) {
        printf("Error: could not open file or backup file\n");
        exit(1);
    }

    char buffer[1024];
    while (fread(buffer, 1, 1024, file) > 0) {
        fwrite(buffer, 1, 1024, backup_file);
    }

    fclose(file);
    fclose(backup_file);
}

int main() {
    BackupFile backup_files[MAX_BACKUP_FILES];
    int num_backup_files = 0;

    char* file_name = "example.txt";
    char backup_file_name[MAX_FILE_NAME_LENGTH];
    sprintf(backup_file_name, "%s.bak", file_name);

    backup_file(file_name, backup_file_name);

    BackupFile* new_backup_file = &backup_files[num_backup_files];
    strcpy(new_backup_file->file_name, file_name);
    strcpy(new_backup_file->backup_file_name, backup_file_name);
    new_backup_file->backup_time = time(NULL);

    num_backup_files++;

    FILE* log_file = fopen("backup_log.txt", "a");
    fprintf(log_file, "Backup created for %s at %s\n", file_name, ctime(&new_backup_file->backup_time));
    fclose(log_file);

    return 0;
}