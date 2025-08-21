//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME 100
#define MAX_PATH 500
#define BACKUP_DIR "backup"

typedef struct {
    char file_name[MAX_FILE_NAME];
    char file_path[MAX_PATH];
    char backup_path[MAX_PATH];
} File;

void create_backup_dir() {
    char cmd[100];
    sprintf(cmd, "mkdir -p %s", BACKUP_DIR);
    system(cmd);
}

void backup_file(File *file) {
    char src_path[MAX_PATH];
    char dest_path[MAX_PATH];

    sprintf(src_path, "%s/%s", file->file_path, file->file_name);
    sprintf(dest_path, "%s/%s", BACKUP_DIR, file->file_name);

    FILE *src_file = fopen(src_path, "rb");
    if (src_file == NULL) {
        printf("Error: Unable to open source file %s\n", src_path);
        return;
    }

    FILE *dest_file = fopen(dest_path, "wb");
    if (dest_file == NULL) {
        printf("Error: Unable to create backup file %s\n", dest_path);
        fclose(src_file);
        return;
    }

    char buffer[1024];
    int bytes_read;

    do {
        bytes_read = fread(buffer, 1, sizeof(buffer), src_file);
        fwrite(buffer, 1, bytes_read, dest_file);
    } while (bytes_read > 0);

    fclose(src_file);
    fclose(dest_file);

    printf("Backup of %s created successfully\n", file->file_name);
}

int main() {
    int num_files;
    printf("Enter the number of files to backup: ");
    scanf("%d", &num_files);

    File files[num_files];

    printf("Enter the file names and paths:\n");
    for (int i = 0; i < num_files; i++) {
        printf("File %d:\n", i+1);
        printf("Name: ");
        scanf("%s", files[i].file_name);

        char file_path[MAX_PATH];
        printf("Path: ");
        scanf("%s", file_path);

        strcat(file_path, "/");
        strcat(file_path, files[i].file_name);
        strcpy(files[i].file_path, file_path);
    }

    create_backup_dir();

    for (int i = 0; i < num_files; i++) {
        backup_file(&files[i]);
    }

    return 0;
}