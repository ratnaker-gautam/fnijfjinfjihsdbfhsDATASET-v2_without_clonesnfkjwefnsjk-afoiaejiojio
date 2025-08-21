//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_FILE_NAME_LEN 256
#define MAX_BACKUP_DIR_LEN 256
#define MAX_BACKUP_FILES 100

typedef struct {
    char name[MAX_FILE_NAME_LEN];
    char backup_dir[MAX_BACKUP_DIR_LEN];
    char backup_file[MAX_BACKUP_DIR_LEN];
    bool is_backup_file;
} FileInfo;

void backup_file(char* file_name, char* backup_dir) {
    char backup_file_name[MAX_BACKUP_DIR_LEN];
    strcpy(backup_file_name, backup_dir);
    strcat(backup_file_name, "/");
    strcat(backup_file_name, file_name);
    printf("Backing up %s to %s\n", file_name, backup_file_name);
}

int main() {
    int num_files;
    printf("Enter the number of files to backup (1-100): ");
    scanf("%d", &num_files);

    if (num_files < 1 || num_files > MAX_BACKUP_FILES) {
        printf("Invalid number of files!\n");
        return 1;
    }

    FileInfo files[num_files];

    for (int i = 0; i < num_files; i++) {
        printf("Enter file name for %d: ", i+1);
        scanf("%s", files[i].name);

        printf("Enter backup directory: ");
        scanf("%s", files[i].backup_dir);

        if (strlen(files[i].backup_dir) == 0) {
            printf("Invalid backup directory!\n");
            return 1;
        }

        strcpy(files[i].backup_file, files[i].backup_dir);
        strcat(files[i].backup_file, "/");
        strcat(files[i].backup_file, files[i].name);
    }

    for (int i = 0; i < num_files; i++) {
        if (files[i].is_backup_file) {
            backup_file(files[i].name, files[i].backup_dir);
        }
    }

    return 0;
}