//Falcon2-11B DATASET v1.0 Category: File Backup System ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct file_info {
    char* filename;
    char* path;
    char* backup_filename;
    char* backup_path;
} FileInfo;

void create_backup(FileInfo* file_info, const char* backup_filename) {
    char* backup_path = malloc(strlen(file_info->path) + strlen(backup_filename) + 2);
    strcpy(backup_path, file_info->path);
    strcat(backup_path, "\\");
    strcat(backup_path, backup_filename);
    
    FILE* src_file = fopen(file_info->path, "rb");
    FILE* backup_file = fopen(backup_path, "wb");
    
    if (src_file == NULL || backup_file == NULL) {
        printf("Error opening files.\n");
        free(backup_path);
        return;
    }
    
    fseek(src_file, 0, SEEK_END);
    long size = ftell(src_file);
    fseek(src_file, 0, SEEK_SET);
    
    char* buffer = malloc(size + 1);
    size_t bytes_read = fread(buffer, 1, size, src_file);
    buffer[bytes_read] = '\0';
    
    fwrite(buffer, 1, size, backup_file);
    fclose(src_file);
    fclose(backup_file);
    free(buffer);
    free(backup_path);
}

void delete_backup(FileInfo* file_info, const char* backup_filename) {
    char* backup_path = malloc(strlen(file_info->path) + strlen(backup_filename) + 2);
    strcpy(backup_path, file_info->path);
    strcat(backup_path, "\\");
    strcat(backup_path, backup_filename);
    
    remove(backup_path);
    free(backup_path);
}

int main() {
    FileInfo file_info;
    file_info.filename = "example.txt";
    file_info.path = "C:\\Users\\User\\Documents";
    file_info.backup_filename = "example_backup.txt";
    file_info.backup_path = "C:\\Users\\User\\Documents\\Backups";
    
    create_backup(&file_info, file_info.backup_filename);
    
    delete_backup(&file_info, file_info.backup_filename);
    
    return 0;
}