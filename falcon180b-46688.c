//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILE_SIZE 1000000 // Maximum size of file to backup (in bytes)
#define BACKUP_DIR "backup" // Directory to store backups in

typedef struct {
    char filename[100]; // Name of the file to backup
    char backup_filename[200]; // Name of the backup file (including path)
    time_t last_backup_time; // Time of the last backup
} FileBackup;

void create_backup_dir() {
    char command[100];
    sprintf(command, "mkdir -p %s", BACKUP_DIR);
    system(command);
}

void backup_file(FileBackup* file) {
    FILE* backup_file = fopen(file->backup_filename, "wb");
    if (backup_file == NULL) {
        printf("Error: Could not open backup file '%s'\n", file->backup_filename);
        return;
    }

    FILE* original_file = fopen(file->filename, "rb");
    if (original_file == NULL) {
        printf("Error: Could not open original file '%s'\n", file->filename);
        fclose(backup_file);
        return;
    }

    char buffer[4096];
    size_t bytes_read;

    while ((bytes_read = fread(buffer, 1, sizeof(buffer), original_file)) > 0) {
        fwrite(buffer, 1, bytes_read, backup_file);
    }

    fclose(original_file);
    fclose(backup_file);

    time_t current_time = time(NULL);
    if (file->last_backup_time == 0 || current_time - file->last_backup_time >= 86400) { // Backup once a day
        printf("Backed up file '%s' to '%s'\n", file->filename, file->backup_filename);
    }

    file->last_backup_time = current_time;
}

int main() {
    create_backup_dir();

    FileBackup file1 = {"test1.txt", "backup/test1_20211201120000.txt", 0};
    FileBackup file2 = {"test2.txt", "backup/test2_20211201120000.txt", 0};

    backup_file(&file1);
    backup_file(&file2);

    return 0;
}