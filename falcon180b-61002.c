//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILE_NAME_LENGTH 256
#define MAX_BACKUP_FILES 100

struct backup_file {
    char file_name[MAX_FILE_NAME_LENGTH];
    time_t backup_time;
};

int backup_file_count = 0;
struct backup_file backup_files[MAX_BACKUP_FILES];

void backup_file(char* file_name) {
    if (backup_file_count >= MAX_BACKUP_FILES) {
        printf("Error: Backup file limit reached.\n");
        return;
    }

    struct backup_file* backup_file = &backup_files[backup_file_count];
    strcpy(backup_file->file_name, file_name);
    backup_file->backup_time = time(NULL);

    backup_file_count++;

    printf("Backup file created: %s\n", backup_file->file_name);
}

void list_backup_files() {
    if (backup_file_count == 0) {
        printf("No backup files found.\n");
        return;
    }

    printf("Backup files:\n");
    for (int i = 0; i < backup_file_count; i++) {
        struct backup_file* backup_file = &backup_files[i];
        printf("%s - %s\n", backup_file->file_name, ctime(&backup_file->backup_time));
    }
}

void restore_file(char* file_name) {
    if (backup_file_count == 0) {
        printf("Error: No backup files found.\n");
        return;
    }

    char backup_file_name[MAX_FILE_NAME_LENGTH];
    sprintf(backup_file_name, "%s.bak", file_name);

    FILE* backup_file = fopen(backup_file_name, "r");
    if (backup_file == NULL) {
        printf("Error: Backup file not found.\n");
        return;
    }

    FILE* original_file = fopen(file_name, "w");
    if (original_file == NULL) {
        printf("Error: Could not open original file.\n");
        fclose(backup_file);
        return;
    }

    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), backup_file)!= NULL) {
        fputs(buffer, original_file);
    }

    fclose(backup_file);
    fclose(original_file);

    printf("File restored: %s\n", file_name);
}

int main() {
    backup_file("test.txt");
    backup_file("test2.txt");

    list_backup_files();

    restore_file("test.txt");

    return 0;
}