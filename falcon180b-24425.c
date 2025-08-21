//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LENGTH 100
#define MAX_BACKUP_FILES 10

typedef struct {
    char file_name[MAX_FILE_NAME_LENGTH];
    time_t backup_time;
} BackupFile;

void backup_file(char* file_name) {
    FILE* backup_file = fopen("backup.txt", "a");
    if (backup_file == NULL) {
        printf("Error: could not open backup file.\n");
        return;
    }

    BackupFile backup;
    strcpy(backup.file_name, file_name);
    backup.backup_time = time(NULL);

    fwrite(&backup, sizeof(BackupFile), 1, backup_file);
    fclose(backup_file);
}

void restore_file(char* file_name) {
    FILE* backup_file = fopen("backup.txt", "r");
    if (backup_file == NULL) {
        printf("Error: could not open backup file.\n");
        return;
    }

    BackupFile backup;
    while (fread(&backup, sizeof(BackupFile), 1, backup_file) == 1) {
        if (strcmp(backup.file_name, file_name) == 0) {
            // File found in backup, restore it
            printf("Restoring %s...\n", file_name);
            FILE* original_file = fopen(file_name, "w");
            if (original_file == NULL) {
                printf("Error: could not open original file.\n");
                return;
            }

            char* line = NULL;
            size_t len = 0;
            ssize_t read = getline(&line, &len, backup_file);
            while (read!= -1) {
                fprintf(original_file, "%s", line);
                read = getline(&line, &len, backup_file);
            }

            fclose(original_file);
            fclose(backup_file);
            return;
        }
    }

    printf("File not found in backup.\n");
    fclose(backup_file);
}

void list_backups() {
    FILE* backup_file = fopen("backup.txt", "r");
    if (backup_file == NULL) {
        printf("Error: could not open backup file.\n");
        return;
    }

    BackupFile backup;
    while (fread(&backup, sizeof(BackupFile), 1, backup_file) == 1) {
        printf("%s - %s\n", ctime(&backup.backup_time), backup.file_name);
    }

    fclose(backup_file);
}

int main() {
    char file_name[MAX_FILE_NAME_LENGTH];
    printf("Enter file name to backup: ");
    scanf("%s", file_name);

    backup_file(file_name);

    printf("\nBackup complete!\n");

    return 0;
}