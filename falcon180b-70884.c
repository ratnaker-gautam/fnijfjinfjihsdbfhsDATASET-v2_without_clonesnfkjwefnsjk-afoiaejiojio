//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LEN 256
#define MAX_FILE_SIZE 100000
#define MAX_BACKUP_DIRS 10

typedef struct {
    char file_name[MAX_FILE_NAME_LEN];
    char backup_dir[MAX_FILE_NAME_LEN];
    time_t last_modified;
} backup_file_t;

int backup_file_count = 0;
backup_file_t backup_files[MAX_FILE_SIZE];

void add_backup_file(char *file_name, char *backup_dir) {
    if (backup_file_count >= MAX_FILE_SIZE) {
        printf("Error: Maximum number of backup files reached.\n");
        return;
    }

    strcpy(backup_files[backup_file_count].file_name, file_name);
    strcpy(backup_files[backup_file_count].backup_dir, backup_dir);
    backup_files[backup_file_count].last_modified = time(NULL);

    backup_file_count++;
}

void backup_files_to_dirs() {
    for (int i = 0; i < backup_file_count; i++) {
        char backup_path[MAX_FILE_NAME_LEN];
        sprintf(backup_path, "%s/%s", backup_files[i].backup_dir, backup_files[i].file_name);

        FILE *backup_file = fopen(backup_path, "wb");
        if (backup_file == NULL) {
            printf("Error: Could not open backup file \"%s\" for writing.\n", backup_path);
            continue;
        }

        FILE *original_file = fopen(backup_files[i].file_name, "rb");
        if (original_file == NULL) {
            printf("Error: Could not open original file \"%s\" for reading.\n", backup_files[i].file_name);
            fclose(backup_file);
            continue;
        }

        char buffer[1024];
        while (fgets(buffer, sizeof(buffer), original_file)!= NULL) {
            fputs(buffer, backup_file);
        }

        fclose(original_file);
        fclose(backup_file);
    }
}

int main() {
    add_backup_file("example.txt", "backup_dir");
    add_backup_file("example2.txt", "backup_dir2");

    backup_files_to_dirs();

    return 0;
}