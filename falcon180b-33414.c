//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILE_SIZE 1000000
#define MAX_BACKUP_DIR_SIZE 100
#define MAX_BACKUP_FILE_SIZE 100

typedef struct {
    char filename[MAX_FILE_SIZE];
    time_t timestamp;
    char backup_dir[MAX_BACKUP_DIR_SIZE];
    char backup_file[MAX_BACKUP_FILE_SIZE];
} FILE_INFO;

void backup_file(FILE_INFO file_info) {
    char backup_path[MAX_BACKUP_DIR_SIZE + MAX_BACKUP_FILE_SIZE + 2];
    strcpy(backup_path, file_info.backup_dir);
    strcat(backup_path, "/");
    strcat(backup_path, file_info.backup_file);

    FILE *backup_file = fopen(backup_path, "wb");

    if (backup_file == NULL) {
        printf("Error: could not create backup file.\n");
        return;
    }

    FILE *original_file = fopen(file_info.filename, "rb");

    if (original_file == NULL) {
        printf("Error: could not open original file.\n");
        fclose(backup_file);
        return;
    }

    char buffer[1024];
    size_t bytes_read;

    while ((bytes_read = fread(buffer, 1, sizeof(buffer), original_file)) > 0) {
        fwrite(buffer, 1, bytes_read, backup_file);
    }

    fclose(original_file);
    fclose(backup_file);

    printf("Backup of %s created at %s.\n", file_info.filename, ctime(&file_info.timestamp));
}

int main() {
    FILE_INFO file_info;

    printf("Enter filename: ");
    scanf("%s", file_info.filename);

    time(&file_info.timestamp);

    printf("Enter backup directory: ");
    scanf("%s", file_info.backup_dir);

    strcpy(file_info.backup_file, file_info.filename);
    strcat(file_info.backup_file, ".bak");

    backup_file(file_info);

    return 0;
}