//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE 1000000 // 1 MB
#define MAX_FILE_NAME_LENGTH 100

typedef struct {
    char filename[MAX_FILE_NAME_LENGTH];
    char backup_filename[MAX_FILE_NAME_LENGTH];
    FILE *file;
    time_t last_modified;
} FileInfo;

void backup_file(FileInfo *file_info) {
    char backup_file_path[MAX_FILE_NAME_LENGTH + 10];
    strcat(backup_file_path, file_info->filename);
    strcat(backup_file_path, ".bak");

    FILE *backup_file = fopen(backup_file_path, "wb");
    if (backup_file == NULL) {
        printf("Error: Failed to create backup file.\n");
        return;
    }

    char buffer[MAX_FILE_SIZE];
    size_t bytes_read;

    rewind(file_info->file);
    while ((bytes_read = fread(buffer, sizeof(char), MAX_FILE_SIZE, file_info->file)) > 0) {
        fwrite(buffer, sizeof(char), bytes_read, backup_file);
    }

    fclose(backup_file);
    printf("Backup created successfully.\n");
}

int main() {
    FILE *file;
    char filename[MAX_FILE_NAME_LENGTH];
    char backup_filename[MAX_FILE_NAME_LENGTH];
    time_t last_modified;

    printf("Enter the name of the file to backup: ");
    scanf("%s", filename);

    file = fopen(filename, "rb");
    if (file == NULL) {
        printf("Error: Failed to open file.\n");
        return 1;
    }

    fseek(file, 0, SEEK_END);
    last_modified = ftell(file);

    rewind(file);

    FileInfo file_info;
    strcpy(file_info.filename, filename);
    strcpy(file_info.backup_filename, filename);
    strcat(file_info.backup_filename, ".bak");
    file_info.last_modified = last_modified;
    file_info.file = file;

    while (1) {
        printf("Enter 'b' to backup file or 'q' to quit: ");
        char choice;
        scanf("%c", &choice);

        if (choice == 'b') {
            backup_file(&file_info);
        } else if (choice == 'q') {
            break;
        } else {
            printf("Invalid choice. Try again.\n");
        }
    }

    fclose(file);
    return 0;
}