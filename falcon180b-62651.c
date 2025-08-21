//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 100

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    time_t backup_time;
} file_backup_t;

file_backup_t files_backup[MAX_FILES];
int num_files_backed_up = 0;

void backup_file(char* file_name) {
    time_t current_time;
    time(&current_time);

    for (int i = 0; i < num_files_backed_up; i++) {
        if (strcmp(files_backup[i].name, file_name) == 0) {
            printf("File already backed up at %s\n", ctime(&files_backup[i].backup_time));
            return;
        }
    }

    if (num_files_backed_up >= MAX_FILES) {
        printf("Maximum number of files reached\n");
        return;
    }

    strcpy(files_backup[num_files_backed_up].name, file_name);
    files_backup[num_files_backed_up].backup_time = current_time;
    num_files_backed_up++;

    printf("File backed up at %s\n", ctime(&current_time));
}

void restore_file(char* file_name) {
    for (int i = 0; i < num_files_backed_up; i++) {
        if (strcmp(files_backup[i].name, file_name) == 0) {
            printf("Restoring file from backup at %s\n", ctime(&files_backup[i].backup_time));
            return;
        }
    }

    printf("File not found in backup\n");
}

void list_files() {
    printf("List of backed up files:\n");
    for (int i = 0; i < num_files_backed_up; i++) {
        printf("%s - %s\n", files_backup[i].name, ctime(&files_backup[i].backup_time));
    }
}

int main() {
    backup_file("test.txt");
    backup_file("test2.txt");
    list_files();
    restore_file("test.txt");
    restore_file("test3.txt");
    return 0;
}