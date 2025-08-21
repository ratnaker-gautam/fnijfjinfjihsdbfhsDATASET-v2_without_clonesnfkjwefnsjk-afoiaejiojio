//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_LENGTH 100
#define MAX_BACKUP_FILES 10

typedef struct {
    char file_name[MAX_FILE_LENGTH];
    time_t last_modified;
} BackupFile;

BackupFile backup_files[MAX_BACKUP_FILES];
int num_backup_files = 0;

void backup_file(char *file_name) {
    FILE *fp = fopen(file_name, "rb");
    if (fp == NULL) {
        printf("Error: unable to open file %s for reading\n", file_name);
        return;
    }

    BackupFile *bf = &backup_files[num_backup_files];
    strcpy(bf->file_name, file_name);
    bf->last_modified = time(NULL);

    num_backup_files++;
}

void restore_file(char *file_name) {
    int i;
    for (i = 0; i < num_backup_files; i++) {
        if (strcmp(file_name, backup_files[i].file_name) == 0) {
            printf("Restoring file %s from backup\n", file_name);

            FILE *fp = fopen(file_name, "wb");
            if (fp == NULL) {
                printf("Error: unable to open file %s for writing\n", file_name);
                return;
            }

            char buffer[1024];
            int bytes_read;
            rewind(fp);
            while ((bytes_read = fread(buffer, sizeof(char), sizeof(buffer), fp)) > 0) {
                fwrite(buffer, sizeof(char), bytes_read, fp);
            }

            fclose(fp);
            return;
        }
    }

    printf("Error: unable to find backup for file %s\n", file_name);
}

int main() {
    backup_file("test.txt");
    backup_file("test2.txt");

    rename("test.txt", "test_old.txt");

    restore_file("test_old.txt");

    return 0;
}