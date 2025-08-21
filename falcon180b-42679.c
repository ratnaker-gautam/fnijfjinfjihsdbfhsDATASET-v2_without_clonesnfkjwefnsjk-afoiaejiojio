//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILE_NAME 256
#define MAX_BACKUP_DIRS 10
#define MAX_BACKUP_DIR_NAME 256

typedef struct {
    char filename[MAX_FILE_NAME];
    time_t timestamp;
} FileInfo;

typedef struct {
    char dirname[MAX_BACKUP_DIR_NAME];
    time_t last_backup_time;
} BackupDir;

int num_backup_dirs = 0;
BackupDir backup_dirs[MAX_BACKUP_DIRS];

void add_backup_dir(const char* dirname) {
    if (num_backup_dirs >= MAX_BACKUP_DIRS) {
        printf("Error: too many backup directories.\n");
        return;
    }

    strcpy(backup_dirs[num_backup_dirs].dirname, dirname);
    backup_dirs[num_backup_dirs].last_backup_time = 0;
    num_backup_dirs++;
}

void backup_file(const char* filename) {
    time_t current_time = time(NULL);
    if (current_time <= backup_dirs[0].last_backup_time) {
        printf("Skipping backup: no changes since last backup.\n");
        return;
    }

    FILE* backup_file = fopen(backup_dirs[0].dirname, "a");
    if (backup_file == NULL) {
        printf("Error: could not open backup file.\n");
        return;
    }

    FileInfo file_info;
    strcpy(file_info.filename, filename);
    file_info.timestamp = current_time;
    fwrite(&file_info, sizeof(FileInfo), 1, backup_file);
    fclose(backup_file);

    backup_dirs[0].last_backup_time = current_time;
}

int main() {
    add_backup_dir("backup_dir1");
    add_backup_dir("backup_dir2");
    backup_file("test.txt");
    backup_file("test.txt");
    backup_file("test2.txt");
    return 0;
}