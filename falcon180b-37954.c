//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILE_NAME_LEN 100
#define MAX_DIR_NAME_LEN 100

typedef struct {
    char file_name[MAX_FILE_NAME_LEN];
    char dir_name[MAX_DIR_NAME_LEN];
    time_t last_modified;
} file_t;

void backup_file(file_t *file) {
    char backup_dir[MAX_DIR_NAME_LEN];
    strcpy(backup_dir, file->dir_name);
    strcat(backup_dir, "/backup/");
    mkdir(backup_dir, 0777);

    char backup_file_name[MAX_FILE_NAME_LEN];
    strcpy(backup_file_name, file->file_name);
    strcat(backup_file_name, ".bak");
    FILE *backup_file = fopen(backup_file_name, "w");

    FILE *original_file = fopen(file->file_name, "r");
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), original_file)!= NULL) {
        fputs(buffer, backup_file);
    }

    fclose(original_file);
    fclose(backup_file);
}

int main() {
    file_t file;
    strcpy(file.file_name, "example.txt");
    strcpy(file.dir_name, "/home/user/example/");
    file.last_modified = time(NULL);

    while (1) {
        sleep(60);

        time_t current_time = time(NULL);
        if (difftime(current_time, file.last_modified) >= 3600) {
            backup_file(&file);
            file.last_modified = current_time;
        }
    }

    return 0;
}