//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME 100
#define MAX_FILE_SIZE 10000

typedef struct {
    char name[MAX_FILE_NAME];
    int size;
} File;

void backup(File* file, char* backup_dir) {
    char backup_name[MAX_FILE_NAME];
    strcpy(backup_name, file->name);
    strcat(backup_name, ".bak");
    FILE* backup_file = fopen(backup_dir, backup_name);
    if (backup_file) {
        fwrite(file->name, sizeof(char), strlen(file->name), backup_file);
        fwrite(&file->size, sizeof(int), 1, backup_file);
        fclose(backup_file);
    }
}

void restore(char* backup_dir, File* file) {
    char backup_name[MAX_FILE_NAME];
    strcpy(backup_name, file->name);
    strcat(backup_name, ".bak");
    FILE* backup_file = fopen(backup_dir, backup_name);
    if (backup_file) {
        fread(file->name, sizeof(char), MAX_FILE_NAME, backup_file);
        fread(&file->size, sizeof(int), 1, backup_file);
        fclose(backup_file);
    }
}

void create_backup(char* backup_dir, File* file) {
    backup(file, backup_dir);
}

void create_restore_backup(char* backup_dir, File* file) {
    restore(backup_dir, file);
}

int main() {
    File file;
    strcpy(file.name, "test.txt");
    file.size = 100;
    char backup_dir[MAX_FILE_NAME];
    strcpy(backup_dir, "backup/");
    create_backup(backup_dir, &file);
    return 0;
}