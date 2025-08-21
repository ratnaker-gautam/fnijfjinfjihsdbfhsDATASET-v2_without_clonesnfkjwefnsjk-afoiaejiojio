//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LENGTH 256
#define BACKUP_DIR "backup"

struct File {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
};

void create_backup_directory() {
    char command[50] = "mkdir -p ";
    strcat(command, BACKUP_DIR);
    system(command);
}

void backup_file(struct File file) {
    char backup_file_name[MAX_FILE_NAME_LENGTH];
    strcpy(backup_file_name, BACKUP_DIR);
    strcat(backup_file_name, "/");
    strcat(backup_file_name, file.name);

    FILE *backup_file = fopen(backup_file_name, "wb");
    if (backup_file == NULL) {
        printf("Error creating backup file: %s\n", backup_file_name);
        return;
    }

    FILE *original_file = fopen(file.name, "rb");
    if (original_file == NULL) {
        printf("Error opening original file: %s\n", file.name);
        fclose(backup_file);
        return;
    }

    char buffer[1024];
    int bytes_read;
    while ((bytes_read = fread(buffer, 1, sizeof(buffer), original_file)) > 0) {
        fwrite(buffer, 1, bytes_read, backup_file);
    }

    fclose(original_file);
    fclose(backup_file);

    printf("Backed up file: %s\n", file.name);
}

int main() {
    create_backup_directory();

    int num_files;
    printf("Enter number of files to backup: ");
    scanf("%d", &num_files);

    struct File files[num_files];

    for (int i = 0; i < num_files; i++) {
        printf("Enter file name for file %d: ", i+1);
        scanf("%s", files[i].name);
        files[i].size = 0;
    }

    for (int i = 0; i < num_files; i++) {
        FILE *file = fopen(files[i].name, "rb");
        if (file == NULL) {
            printf("Error opening file: %s\n", files[i].name);
            continue;
        }

        fseek(file, 0, SEEK_END);
        files[i].size = ftell(file);
        rewind(file);
        fclose(file);

        backup_file(files[i]);
    }

    return 0;
}