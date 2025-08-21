//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILE_SIZE 100000
#define BUFFER_SIZE 1024

typedef struct {
    char filename[MAX_FILE_SIZE];
    time_t timestamp;
} backup_file_t;

backup_file_t *backup_files;
int num_backup_files;

void backup_file(char *filename) {
    backup_file_t *new_file = (backup_file_t *)malloc(sizeof(backup_file_t));
    strcpy(new_file->filename, filename);
    new_file->timestamp = time(NULL);
    backup_files = (backup_file_t *)realloc(backup_files, sizeof(backup_file_t) * ++num_backup_files);
    backup_files[num_backup_files - 1] = *new_file;
    free(new_file);
}

void restore_file(char *filename) {
    backup_file_t *found_file = NULL;
    int i;
    for (i = 0; i < num_backup_files; i++) {
        if (strcmp(backup_files[i].filename, filename) == 0) {
            found_file = &backup_files[i];
            break;
        }
    }
    if (found_file!= NULL) {
        printf("Restoring %s from backup created on %s\n", filename, ctime(&found_file->timestamp));
    } else {
        printf("No backup found for %s\n", filename);
    }
}

void list_backups() {
    int i;
    for (i = 0; i < num_backup_files; i++) {
        printf("%s - %s\n", backup_files[i].filename, ctime(&backup_files[i].timestamp));
    }
}

int main() {
    backup_files = (backup_file_t *)malloc(sizeof(backup_file_t));
    num_backup_files = 0;
    backup_file("example.txt");
    backup_file("example2.txt");
    list_backups();
    restore_file("example.txt");
    restore_file("nonexistent.txt");
    return 0;
}