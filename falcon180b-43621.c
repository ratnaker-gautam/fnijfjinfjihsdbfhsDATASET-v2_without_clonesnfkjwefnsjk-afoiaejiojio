//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILE_NAME_LEN 256
#define MAX_FILE_SIZE 1024 * 1024 * 10 // 10MB

typedef struct {
    char filename[MAX_FILE_NAME_LEN];
    FILE *file;
    time_t last_modified;
    char backup_filename[MAX_FILE_NAME_LEN];
} FileBackup;

void backup_file(FileBackup *file_backup) {
    char backup_dir[MAX_FILE_NAME_LEN];
    strcpy(backup_dir, "backups/");
    strcat(backup_dir, file_backup->filename);
    strcat(backup_dir, ".bak");

    FILE *backup_file = fopen(backup_dir, "wb");
    if (backup_file == NULL) {
        printf("Error: could not create backup file %s\n", backup_dir);
        exit(1);
    }

    char buffer[1024];
    int bytes_read = 0;
    while ((bytes_read = fread(buffer, 1, sizeof(buffer), file_backup->file)) > 0) {
        fwrite(buffer, 1, bytes_read, backup_file);
    }

    fclose(backup_file);
    printf("Backup of %s created: %s\n", file_backup->filename, backup_dir);
}

int main() {
    FILE *file = fopen("example.txt", "r+");
    if (file == NULL) {
        printf("Error: could not open file example.txt\n");
        exit(1);
    }

    char filename[MAX_FILE_NAME_LEN];
    strcpy(filename, "example.txt");

    FileBackup file_backup = {
       .filename = filename,
       .file = file,
       .last_modified = time(NULL),
       .backup_filename = ""
    };

    char input[MAX_FILE_NAME_LEN];
    printf("Enter filename to backup (leave blank to backup all files): ");
    scanf("%s", input);
    if (strcmp(input, "")!= 0) {
        strcpy(file_backup.filename, input);
    }

    printf("Enter backup directory: ");
    scanf("%s", file_backup.backup_filename);

    while (1) {
        time_t current_time = time(NULL);
        if (current_time - file_backup.last_modified >= 60) { // backup every minute
            backup_file(&file_backup);
        }
        sleep(1);
    }

    return 0;
}