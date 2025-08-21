//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LENGTH 256
#define MAX_FILE_PATH_LENGTH 1024

typedef struct {
    char file_name[MAX_FILE_NAME_LENGTH];
    char file_path[MAX_FILE_PATH_LENGTH];
    time_t last_modified;
} file_t;

void backup_file(file_t* file) {
    char backup_path[MAX_FILE_PATH_LENGTH];
    strcpy(backup_path, file->file_path);
    strcat(backup_path, ".bak");

    FILE* backup_file = fopen(backup_path, "w");
    if (backup_file == NULL) {
        printf("Error: Failed to create backup file\n");
        return;
    }

    FILE* source_file = fopen(file->file_path, "r");
    if (source_file == NULL) {
        printf("Error: Failed to open source file\n");
        fclose(backup_file);
        remove(backup_path);
        return;
    }

    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), source_file)!= NULL) {
        fputs(buffer, backup_file);
    }

    fclose(source_file);
    fclose(backup_file);
}

void restore_file(file_t* file) {
    char backup_path[MAX_FILE_PATH_LENGTH];
    strcpy(backup_path, file->file_path);
    strcat(backup_path, ".bak");

    FILE* backup_file = fopen(backup_path, "r");
    if (backup_file == NULL) {
        printf("Error: Failed to open backup file\n");
        return;
    }

    FILE* source_file = fopen(file->file_path, "w");
    if (source_file == NULL) {
        printf("Error: Failed to create source file\n");
        fclose(backup_file);
        remove(backup_path);
        return;
    }

    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), backup_file)!= NULL) {
        fputs(buffer, source_file);
    }

    fclose(backup_file);
    fclose(source_file);
}

int main() {
    file_t file;
    strcpy(file.file_name, "example.txt");
    strcpy(file.file_path, "/path/to/example.txt");
    file.last_modified = time(NULL);

    backup_file(&file);
    restore_file(&file);

    return 0;
}