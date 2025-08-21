//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 100

typedef struct {
    char file_name[MAX_FILE_NAME_LENGTH];
    time_t last_modified;
} FileInfo;

FileInfo files[MAX_FILES];
int num_files = 0;

void add_file(char* file_name) {
    strncpy(files[num_files].file_name, file_name, MAX_FILE_NAME_LENGTH);
    files[num_files].last_modified = time(NULL);
    num_files++;
}

void backup_files(char* backup_dir) {
    for (int i = 0; i < num_files; i++) {
        char backup_file_path[MAX_FILE_NAME_LENGTH * 2];
        strcpy(backup_file_path, backup_dir);
        strcat(backup_file_path, "/");
        strcat(backup_file_path, files[i].file_name);

        FILE* backup_file = fopen(backup_file_path, "w");
        if (backup_file == NULL) {
            printf("Error: Could not create backup file %s\n", backup_file_path);
            continue;
        }

        FILE* original_file = fopen(files[i].file_name, "r");
        if (original_file == NULL) {
            printf("Error: Could not open original file %s\n", files[i].file_name);
            fclose(backup_file);
            remove(backup_file_path);
            continue;
        }

        char buffer[1024];
        while (fgets(buffer, sizeof(buffer), original_file)!= NULL) {
            fputs(buffer, backup_file);
        }

        fclose(original_file);
        fclose(backup_file);
    }
}

int main() {
    add_file("file1.txt");
    add_file("file2.txt");
    add_file("file3.txt");

    backup_files("backup_dir");

    return 0;
}