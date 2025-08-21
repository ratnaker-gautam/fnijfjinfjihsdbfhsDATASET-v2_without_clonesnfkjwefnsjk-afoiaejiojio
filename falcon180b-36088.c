//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_SIZE 1000000
#define MAX_FILE_NAME_LENGTH 100
#define MAX_BACKUP_DIR_LENGTH 200
#define MAX_BACKUP_FILE_LENGTH 200

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    char path[MAX_FILE_NAME_LENGTH];
    char backup_path[MAX_BACKUP_DIR_LENGTH];
    char backup_file[MAX_BACKUP_FILE_LENGTH];
    int size;
} file_t;

void backup_file(file_t *file) {
    char backup_dir[MAX_BACKUP_DIR_LENGTH];
    strcpy(backup_dir, file->backup_path);
    strcat(backup_dir, "/");
    mkdir(backup_dir, 0777);

    char backup_file_path[MAX_BACKUP_FILE_LENGTH];
    strcpy(backup_file_path, backup_dir);
    strcat(backup_file_path, file->backup_file);

    FILE *backup_file = fopen(backup_file_path, "w");

    if (backup_file == NULL) {
        printf("Error: Failed to create backup file %s\n", backup_file_path);
        exit(1);
    }

    FILE *file_ptr = fopen(file->path, "r");

    if (file_ptr == NULL) {
        printf("Error: Failed to open file %s\n", file->path);
        exit(1);
    }

    char buffer[MAX_FILE_SIZE];
    int bytes_read;

    while ((bytes_read = fread(buffer, 1, MAX_FILE_SIZE, file_ptr)) > 0) {
        fwrite(buffer, 1, bytes_read, backup_file);
    }

    fclose(file_ptr);
    fclose(backup_file);

    printf("Backup file %s created successfully\n", backup_file_path);
}

int main() {
    int num_files;
    printf("Enter the number of files to backup: ");
    scanf("%d", &num_files);

    file_t files[num_files];

    for (int i = 0; i < num_files; i++) {
        printf("Enter the name of the file to backup: ");
        scanf("%s", files[i].name);

        printf("Enter the path of the file to backup: ");
        scanf("%s", files[i].path);

        printf("Enter the backup directory path: ");
        scanf("%s", files[i].backup_path);

        strcat(files[i].backup_path, "/");

        printf("Enter the backup file name: ");
        scanf("%s", files[i].backup_file);

        files[i].size = 0;
    }

    for (int i = 0; i < num_files; i++) {
        backup_file(&files[i]);
    }

    return 0;
}