//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILE_NAME_LENGTH 100
#define MAX_BACKUP_DIR_LENGTH 100

typedef struct {
    char file_name[MAX_FILE_NAME_LENGTH];
    time_t last_modified;
    char backup_dir[MAX_BACKUP_DIR_LENGTH];
} file_t;

void backup_file(file_t* file) {
    char backup_path[MAX_BACKUP_DIR_LENGTH + strlen(file->file_name) + 2];
    strcpy(backup_path, file->backup_dir);
    strcat(backup_path, "/");
    strcat(backup_path, file->file_name);

    FILE* backup_file = fopen(backup_path, "wb");
    if (backup_file == NULL) {
        printf("Error: Failed to create backup file %s\n", backup_path);
        return;
    }

    FILE* input_file = fopen(file->file_name, "rb");
    if (input_file == NULL) {
        printf("Error: Failed to open input file %s\n", file->file_name);
        fclose(backup_file);
        return;
    }

    char buffer[1024];
    while (fread(buffer, 1, 1024, input_file) > 0) {
        fwrite(buffer, 1, 1024, backup_file);
    }

    fclose(input_file);
    fclose(backup_file);
}

int main() {
    file_t files[] = {
        {"file1.txt", time(NULL), "backup_dir1"},
        {"file2.txt", time(NULL), "backup_dir2"},
        {"file3.txt", time(NULL), "backup_dir3"}
    };

    int num_files = sizeof(files) / sizeof(file_t);

    for (int i = 0; i < num_files; i++) {
        printf("Backing up file %s to directory %s\n", files[i].file_name, files[i].backup_dir);
        backup_file(&files[i]);
    }

    return 0;
}