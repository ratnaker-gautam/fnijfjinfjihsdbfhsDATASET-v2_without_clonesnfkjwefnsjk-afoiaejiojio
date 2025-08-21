//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FILE_NAME_LEN 100
#define MAX_FILE_PATH_LEN 256
#define BUFFER_SIZE 1024

typedef struct {
    char file_name[MAX_FILE_NAME_LEN];
    char file_path[MAX_FILE_PATH_LEN];
    time_t last_modified;
} FileInfo;

void backup_file(FileInfo *file_info) {
    char backup_path[MAX_FILE_PATH_LEN];
    strcpy(backup_path, file_info->file_path);
    strcat(backup_path, ".bak");

    FILE *backup_file = fopen(backup_path, "wb");
    if (backup_file == NULL) {
        printf("Error: Could not create backup file.\n");
        return;
    }

    FILE *original_file = fopen(file_info->file_path, "rb");
    if (original_file == NULL) {
        printf("Error: Could not open original file.\n");
        fclose(backup_file);
        return;
    }

    char buffer[BUFFER_SIZE];
    while (fgets(buffer, BUFFER_SIZE, original_file)!= NULL) {
        fputs(buffer, backup_file);
    }

    fclose(original_file);
    fclose(backup_file);
}

int main() {
    FILE *file = fopen("file.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    FileInfo file_info;
    strcpy(file_info.file_name, "file.txt");
    strcpy(file_info.file_path, "file.txt");
    file_info.last_modified = time(NULL);

    backup_file(&file_info);

    fclose(file);
    return 0;
}